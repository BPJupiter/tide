// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////
// Generated Code

#include "generated/tide.meta.c"


//////////////////////////////
// Main Layer Top-Level Calls

internal void
ti_init(Cmd_Line *cmdline)
{
    Temp scratch = scratch_begin(0, 0);

    // initialise graphical state and create window
    Arena *arena = arena_alloc();
    ti_state = push_array(arena, TI_State, 1);
    ti_state->arena = arena;
    ti_state->c2u_arena = arena_alloc();
    ti_state->os_window = wm_window_open(r2f32p(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT),
                                         WM_WindowFlag_UseDefaultPosition,
                                         s("TIDE"));
    ti_state->r_window = r_window_equip(ti_state->os_window);
    ti_state->ui = ui_state_alloc();
    ti_state->font = fnt_tag_from_path(s("P:/tide/data/Inconsolata-Regular.ttf"));
    ti_state->font_size = 16.f;

    // set paths
    ti_state->exe = cmdline->inputs.first->string;//full_path_from_path(ti_state->arena, cmdline->inputs.first->string);
    ti_state->c2u_memory_id = str8f(ti_state->arena, "%I64x", u64_hash_from_str8(ti_state->exe));
    ti_state->u2c_memory_id = str8f(ti_state->arena, "%I64x", u64_hash_from_str8(ti_state->exe));

    ti_state->dll = cmd_line_string(cmdline, s("tidelib_dll"));
    if(!cmd_line_has_flag(cmdline, s("tidelib_dll")))
    {
        String8 exe_folder = str8_chop_last_slash(get_process_info()->binary_file_path);
        String8 dll_folder = path_normalized_from_string(scratch.arena, exe_folder);
        ti_state->dll = str8_cat(dll_folder, s("/tidelib.dll"));
    }
    
    // create suspended child process
    Process_Launch_Params params = {0};
    {
        str8_list_push(scratch.arena, &params.cmd_line, ti_state->exe);
        str8_list_push(scratch.arena, &params.cmd_line, str8_cat(scratch.arena, s("--tidelib_dll="), ti_state->dll));
        str8_list_push(scratch.arena, &params.cmd_line, str8_cat(scratch.arena, s("--tide_c2u_id="), ti_state->c2u_memory_id));
        str8_list_push(scratch.arena, &params.cmd_line, str8_cat(scratch.arena, s("--tide_u2c_id="), ti_state->u2c_memory_id));
        params.flags |= ProcessLaunchFlag_CreateSuspended;
        params.flags |= ProcessLaunchFlag_InheritEnv;
    }
    Rich_Process process = hk_parent_create_process_with_dll(&params, ti_state->dll, 0);

    // initialise shared memory
    String8 c2u_identifier = str8_cat(scratch.arena, s("c2u_"), ti_state->c2u_memory_id);
    ti_state->c2u_queue = m_event_queue_alloc(.memory_name_identifier = c2u_identifier);

    String8 u2c_identifier = str8_cat(scratch.arena, s("u2c_"), ti_state->u2c_memory_id);
    //

    // first paint
    wm_window_first_paint(ti_state->os_window);
    
    // begin execution of child process
    hk_parent_start_process_with_hooks(process);

    scratch_end(scratch);    
}

internal void
ti_frame(void)
{
    ProfBeginFunction();
    Temp scratch = scratch_begin(0, 0);

    ////////////////////////
    // animate all views
    f32 slow_rate = 1 - pow_f32(2, (-10.f*ti_state->frame_dt));
    f32 fast_rate = 1 - pow_f32(2, (-40.f*ti_state->frame_dt));
    {
        f32 scroll_x_diff = (-ti_state->scroll_pos.x.off);
        f32 scroll_y_diff = (-ti_state->scroll_pos.y.off);
        ti_state->scroll_pos.x.off += scroll_x_diff*fast_rate;
        ti_state->scroll_pos.y.off += scroll_y_diff*fast_rate;
        if(abs_f32(scroll_x_diff) <= 0.01f)
        {
            ti_state->scroll_pos.x.off = 0;
        }
        if(abs_f32(scroll_y_diff) <= 0.01)
        {
            ti_state->scroll_pos.y.off = 0;
        }
    }

    ////////////////////////
    // get events from the OS
    //
    WM_Event_List wm_events = wm_get_events(scratch.arena, 0);

    ////////////////////
    // pick target hz
    f32 target_hz = wm_get_system_info()->default_refresh_rate;

    ////////////////////
    // target hz -> delta time
    ti_state->frame_dt = 1.f / target_hz;

    ///////////////////
    // consume events
    for(WM_Event *wm_event = wm_events.first; wm_event != 0; wm_event = wm_event->next)
    {
        UI_Event ui_event = {0};
        UI_EventKind kind = UI_EventKind_Null;
        switch(wm_event->kind)
        {
            default:{}break;
            case WM_EventKind_Press:     {kind = UI_EventKind_Press;}break;
            case WM_EventKind_Release:   {kind = UI_EventKind_Release;}break;
            case WM_EventKind_MouseMove: {kind = UI_EventKind_MouseMove;}break;
            case WM_EventKind_Text:      {kind = UI_EventKind_Text;}break;
            case WM_EventKind_Scroll:    {kind = UI_EventKind_Scroll;}break;
        }
        if(wm_event->kind == WM_EventKind_WindowClose)
        {
            ti_state->quit = 1;
            break;
        }

        ui_event.kind         = kind;
        ui_event.key          = wm_event->key;
        ui_event.modifiers    = wm_event->modifiers;
        ui_event.string       = wm_event->character ? str8_from_32(ui_build_arena(), str32(&wm_event->character, 1)) : str8_zero();
        ui_event.paths        = str8_list_copy(ui_build_arena(), &wm_event->strings);
        ui_event.pos          = wm_event->pos;
        ui_event.delta_2f32   = wm_event->delta;
        ui_event.timestamp_us = wm_event->timestamp_us;
        ui_event_list_push(scratch.arena, &ti_state->ui_events, &ui_event);
    }

    dr_begin_frame(ti_state->font);
    ui_select_state(ti_state->ui);

    /////////////////////
    // gather events
    //
    M_Event_Node *try = push_array(scratch.arena, M_Event_Node, 1);
    for(;m_event_try_dequeue(ti_state->c2u_queue, &try->v);)
    {
        M_Event_Node *event = push_array(ti_state->c2u_arena, M_Event_Node, 1);
        MemoryCopyStruct(event, try);
        SLLQueuePush(ti_state->c2u_events.first, ti_state->c2u_events.last, event);
        ti_state->c2u_events.count += 1;
    }

    /////////////////////
    // compute window's theme
    //
    {
        Access *access = access_open();
        
        struct
        {
            String8 tag;
            u32 rgba;
        } patterns[] =
        {
            {s("border"), 0x404040ff},
            {s("background"), 0x1f1f1fff},
            {s("text"), 0xe5e5e5ff},
            {s("drop_shadow"), 0x0000007f},
        };
        typedef struct Theme_Pattern_Node Theme_Pattern_Node;
        struct Theme_Pattern_Node
        {
            Theme_Pattern_Node *next;
            UI_Theme_Pattern pattern;
        };
        Theme_Pattern_Node *first_pattern = 0;
        Theme_Pattern_Node *last_pattern = 0;
        u64 pattern_count = 0;
        for(u64 it = 0; it < ArrayCount(patterns); it += 1)
        {
            u8 split_char = ' ';
            String8_List tags = str8_split(scratch.arena, patterns[it].tag, &split_char, 1, 0);
            Vec4f32 color_linear = linear_from_srgba(rgba_from_u32(patterns[it].rgba));
            Theme_Pattern_Node *node = push_array(scratch.arena, Theme_Pattern_Node, 1);
            node->pattern.tags = str8_array_from_list(scratch.arena, &tags);
            node->pattern.linear = color_linear;
            SLLQueuePush(first_pattern, last_pattern, node);
            pattern_count += 1;
        }

        ti_state->theme = push_array(scratch.arena, UI_Theme, 1);
        ti_state->theme->patterns_count = pattern_count;
        ti_state->theme->patterns = push_array(scratch.arena, UI_Theme_Pattern, ti_state->theme->patterns_count);
        {
            u64 it = 0;
            for(Theme_Pattern_Node *n = first_pattern; n != 0; n = n->next, it += 1)
            {
                ti_state->theme->patterns[it] = n->pattern;
            }
        }

        access_close(access);
    }
    
    //////////////
    // build UI
    UI_Icon_Info icon_info = {0};
    UI_Animation_Info animation_info = {0};
    {
        animation_info.hot_animation_rate     = 1.f;
        animation_info.active_animation_rate  = 1.f;
        animation_info.focus_animation_rate   = 1.f;
        animation_info.tooltip_animation_rate = 1.f;
        animation_info.menu_animation_rate    = 1.f;
        animation_info.scroll_animation_rate  = 1.f;
    }
    
    ui_begin_build(ti_state->os_window, &ti_state->ui_events, &icon_info, ti_state->theme, &animation_info, ti_state->frame_dt, ti_state->frame_dt);
    ui_push_font(ti_state->font);
    ui_push_font_size(ti_state->font_size);
    ui_push_text_padding(floor_f32(ti_state->font_size * 0.3f));

    ////////////////////////////
    //- rjf: @window_ui_part calculate top-level rectangles/sizes
    //
    f32 window_edge_px = ui_top_font_size()*0.2f;
    Rng2f32 window_rect = wm_client_rect_from_window(ti_state->os_window);
    Vec2f32 window_rect_dim = dim_2f32(window_rect);
    f32 top_bar_dim_px = floor_f32(ui_top_font_size()*3.f);
    Rng2f32 top_bar_rect = r2f32p(window_rect.x0, window_rect.y0, window_rect.x0+window_rect_dim.x, window_rect.y0+top_bar_dim_px);
    Rng2f32 bottom_bar_rect = r2f32p(window_rect.x0, window_rect_dim.y - top_bar_dim_px, window_rect.x0+window_rect_dim.x, window_rect.y0+window_rect_dim.y);
    Rng2f32 content_rect = r2f32p(window_rect.x0, top_bar_rect.y1 + window_edge_px*1.5f, window_rect.x0+window_rect_dim.x, bottom_bar_rect.y0);
    content_rect = pad_2f32(content_rect, -window_edge_px);
    
    ui_set_next_flags(UI_BoxFlag_AllowOverflowY);
    UI_PaneF(content_rect, "###ctx_dev_menu")
    {
        ui_labelf("Network Events From Process: %S: %I64u", ti_state->exe, ti_state->c2u_events.count);
        ui_divider(ui_em(1.f, 1.f));
        ui_labelf("Local DNS servers:");
        NET_Endpoint_List local_dns_endpoints = dns_get_local_nameserver_endpoints(scratch.arena);
        for(NET_Endpoint_Node *n = local_dns_endpoints.first; n != 0; n = n->next)
        {
            ui_labelf("%S", net_string_from_endpoint(scratch.arena, n->v));
        }
        ui_divider(ui_em(1.f, 1.f));

        UI_Scroll_List_Params scroll_list_params = {0};
        scroll_list_params.flags         = UI_ScrollListFlag_All;
        scroll_list_params.row_height_px = ui_top_font_size()*1.5f;
        scroll_list_params.dim_px        = dim_2f32(content_rect);
        scroll_list_params.item_range    = r1s64(0, ti_state->c2u_events.count);
        scroll_list_params.cursor_min_is_empty_selection[Axis2_Y] = 1;
        
        Rng1s64 visible_range = {0};
        UI_Scroll_List_Signal sig = {0};
        UI_ScrollList(&scroll_list_params, &ti_state->scroll_pos.y,
                      0,
                      0,
                      &visible_range,
                      &sig)
        {
            M_Event_Array c2u_event_array = m_event_array_from_list(scratch.arena, ti_state->c2u_events);
            for(s64 it = visible_range.min; it < visible_range.max; it += 1)
            {
                M_Event *event = &c2u_event_array.v[it];
                UI_Box *row = ui_build_box_from_stringf(UI_BoxFlag_DrawBackground|UI_BoxFlag_Clickable, "row_%I64x", it);
                UI_Parent(row)
                {
                    ui_labelf("%I64u | (PID=%I32u, TID=%I32u) :: %S :: (%S --> %S)", it, event->pid, event->tid, m_string_from_network_function_kind(event->network_function_kind), net_string_from_endpoint(scratch.arena, event->source_endpoint), net_string_from_endpoint(scratch.arena, event->target_endpoint));
                }
            }
        }
    }

    ui_end_build();

    /////////////////
    // draw UI
    //
    ti_state->draw_bucket = dr_bucket_make();
    DR_BucketScope(ti_state->draw_bucket)
        ProfScope("draw UI")
    {
        Temp scratch = scratch_begin(0, 0);
        f32 box_sqiush_epsilon = 0.001f;
        Rng2f32 window_rect = wm_client_rect_from_window(ti_state->os_window);

        // unpack settings
        f32 rounded_corner_amount = 0.f;
        f32 border_softness = 1.f;
        Vec4f32 base_background_color = ui_color_from_name(str8_lit("background"));
        Vec4f32 base_border_color = ui_color_from_name(str8_lit("border"));
        Vec4f32 drop_shadow_color = ui_color_from_name(str8_lit("drop_shadow"));
        
        // draw background color
        {
            dr_rect(wm_client_rect_from_window(ti_state->os_window), base_background_color, 0, 0, 0);
        }

        // draw window border
        {
            dr_rect(wm_client_rect_from_window(ti_state->os_window), base_border_color, 0, 1.f, rounded_corner_amount*0.5f);
        }

        // recurse & draw
        for(UI_Box *box = ui_root_from_state(ti_state->ui); !ui_box_is_nil(box);)
        {
            // get corner radii
            f32 box_corner_radii[Corner_COUNT] =
            {
                box->corner_radii[Corner_00]*rounded_corner_amount,
                box->corner_radii[Corner_01]*rounded_corner_amount,
                box->corner_radii[Corner_10]*rounded_corner_amount,
                box->corner_radii[Corner_11]*rounded_corner_amount,
            };
            
            // get recursion
            UI_Box_Rec rec = ui_box_rec_df_post(box, &ui_nil_box);

            // push transparency
            if(box->transparency != 0)
            {
                dr_push_transparency(box->transparency);
            }

            // draw drop shadow
            if(box->flags & UI_BoxFlag_DrawDropShadow)
            {
                Rng2f32 drop_shadow_rect = shift_2f32(pad_2f32(box->rect, 8), v2f32(4, 4));
                R_Rect2D_Inst *inst = dr_rect(drop_shadow_rect, drop_shadow_color, 0.8f, 0, 8.f);
                MemoryCopyArray(inst->corner_radii, box_corner_radii);
            }

            // blur background
            if(box->flags & UI_BoxFlag_DrawBackgroundBlur)
            {
                R_Pass_Params_Blur *params = dr_blur(pad_2f32(box->rect, 1.f), box->blur_size*(1-box->transparency), 0);
                MemoryCopyArray(params->corner_radii, box_corner_radii);
            }

            // rjf: compute effective active t
            f32 effective_active_t = box->active_t;
            if(!(box->flags & UI_BoxFlag_DrawActiveEffects))
            {
                effective_active_t = 0;
            }
            f32 t = box->hot_t*(1-effective_active_t);

            // compute background color
            Vec4f32 box_background_color = box->background_color;

            // draw box
            if(box->flags & UI_BoxFlag_DrawBackground)
            {
                Rng2f32 box_bg_rect = r2f32p(box->rect.x0 + box->visual_margin.x,
                                             box->rect.y0 + box->visual_margin.y,
                                             box->rect.x1 - box->visual_margin.x,
                                             box->rect.y1 - box->visual_margin.y);

                // hot effect extension (drop shadow)
                if(box->flags & UI_BoxFlag_DrawHotEffects)
                {
                    Rng2f32 drop_shadow_rect = shift_2f32(pad_2f32(box_bg_rect, 8), v2f32(4, 4));
                    Vec4f32 color = drop_shadow_color;
                    color.w *= t*box_background_color.w;
                    dr_rect(drop_shadow_rect, color, 0.8f, 0, 8.f);
                }

                // draw background
                R_Rect2D_Inst *inst = dr_rect(pad_2f32(box_bg_rect, 1.f), box_background_color, 0, 0, border_softness*1.f);
                MemoryCopyArray(inst->corner_radii, box_corner_radii);

                // hot effect extension
                if(box->flags & UI_BoxFlag_DrawHotEffects)
                {
                    bool32 is_hot = !ui_key_match(box->key, ui_key_zero()) && ui_key_match(box->key, ui_hot_key());
                    Vec4f32 hover_color = ui_color_from_tags_key_name(box->tags_key, str8_lit("hover"));
          
                    // brighten
                    if(is_hot)
                    {
                        Vec4f32 color = hover_color;
                        color.w *= 0.015f;
                        R_Rect2D_Inst *inst = dr_rect(pad_2f32(box_bg_rect, 1.f), v4f32(0, 0, 0, 0), 0, 0, border_softness*1.f);
                        inst->colors[Corner_00] = color;
                        inst->colors[Corner_10] = color;
                        inst->colors[Corner_01] = color;
                        inst->colors[Corner_11] = color;
                        MemoryCopyArray(inst->corner_radii, box_corner_radii);
                    }
                }

                // active effect extension
                if(box->flags & UI_BoxFlag_DrawActiveEffects)
                {
                    // @todo
                }
            }

            // draw string
            if(box->flags & UI_BoxFlag_DrawText)
            {
                Vec2f32 text_position = ui_box_text_position(box);
                if(DEV_draw_ui_text_pos)
                {
                    dr_rect(r2f32p(text_position.x-4, text_position.y-4, text_position.x+4, text_position.y+4),
                            v4f32(1, 0, 1, 1), 1, 0, 1);
                }
                f32 max_x = 100000.f;
                FNT_Run ellipses_run = {0};
                if(!(box->flags & UI_BoxFlag_DisableTextTrunc))
                {
                    FNT_Tag ellipses_font = box->font;
                    f32 ellipses_size = box->font_size;
                    FNT_RasterFlags ellipses_raster_flags = box->text_raster_flags;
                    if(box->display_fstrs.last)
                    {
                        ellipses_font = box->display_fstrs.last->v.params.font;
                        ellipses_size = box->display_fstrs.last->v.params.size;
                        ellipses_raster_flags = box->display_fstrs.last->v.params.raster_flags;
                    }
                    max_x = (box->rect.x1-text_position.x);
                    ellipses_run = fnt_run_from_string(ellipses_font, ellipses_size, 0, box->tab_size, ellipses_raster_flags, str8_lit("..."));
                }
                if(box->flags & UI_BoxFlag_HasFuzzyMatchRanges) UI_TagF("match")
                {
                    Vec4f32 match_color = ui_color_from_tags_key_name(ui_top_tags_key(), str8_lit("background"));
                    dr_truncated_fancy_run_fuzzy_matches(text_position, &box->display_fruns, max_x, &box->fuzzy_match_ranges, match_color);
                }
                dr_truncated_fancy_run_list(text_position, &box->display_fruns, max_x, ellipses_run);
            }

            // push clip
            if(box->flags & UI_BoxFlag_Clip)
            {
                Rng2f32 top_clip = dr_top_clip();
                Rng2f32 new_clip = pad_2f32(box->rect, -1);
                if(top_clip.x1 != 0 || top_clip.y1 != 0)
                {
                    new_clip = intersect_2f32(new_clip, top_clip);
                }
                dr_push_clip(new_clip);
            }

            // custom draw list
            if(box->flags & UI_BoxFlag_DrawBucket)
            {
                Mat3x3f32 xform = make_translate_3x3f32(box->position_delta);
                DR_XForm2DScope(xform)
                {
                    dr_sub_bucket(box->draw_bucket);
                }
            }

            // call custom draw callback
            if(box->custom_draw != 0)
            {
                box->custom_draw(box, box->custom_draw_user_data);
            }

            // pop
            {
                s32 pop_idx = 0;
                for(UI_Box *b = box; !ui_box_is_nil(b) && pop_idx <= rec.pop_count; b = b->parent)
                {
                    pop_idx += 1;
                    if(b == box && rec.push_count != 0)
                    {
                        continue;
                    }

                    // pop clips
                    if(b->flags & UI_BoxFlag_Clip)
                    {
                        dr_pop_clip();
                    }

                    // rjf: get corner radii
                    f32 b_corner_radii[Corner_COUNT] =
                    {
                        b->corner_radii[Corner_00]*rounded_corner_amount,
                        b->corner_radii[Corner_01]*rounded_corner_amount,
                        b->corner_radii[Corner_10]*rounded_corner_amount,
                        b->corner_radii[Corner_11]*rounded_corner_amount,
                    };

                    // draw border
                    if(b->flags & UI_BoxFlag_DrawBorder)
                    {
                        Vec4f32 border_color = b->border_color;
                        Rng2f32 b_border_rect = r2f32p(b->rect.x0 - 1.f + b->visual_margin.x,
                                                       b->rect.y0 - 1.f + b->visual_margin.y,
                                                       b->rect.x1 + 1.f - b->visual_margin.x,
                                                       b->rect.y1 + 1.f - b->visual_margin.y);
                        R_Rect2D_Inst *inst = dr_rect(b_border_rect, border_color, 0, 1.f, border_softness*1.f);
                        MemoryCopyArray(inst->corner_radii, b_corner_radii);

                        // hover effect
                        if(b->flags & UI_BoxFlag_DrawHotEffects)
                        {
                            Vec4f32 color = ui_color_from_tags_key_name(box->tags_key, s("hover"));
                            if(ui_key_match(b->key, ui_key_zero()) || !ui_key_match(b->key, ui_hot_key()))
                            {
                                color.w *= b->hot_t;
                            }
                            color.w *= 0.01f;
                            R_Rect2D_Inst *inst = dr_rect(b_border_rect, color, 1.f, 1.f, 1.f);
                            MemoryCopyArray(inst->corner_radii, b_corner_radii);
                        }
                    }

                    // draw scroll fade
                    if(b->flags & (UI_BoxFlag_DrawFadeTop|UI_BoxFlag_DrawFadeBottom|UI_BoxFlag_DrawFadeLeft|UI_BoxFlag_DrawFadeRight))
                    {
                        // @todo
                    }

                    // debug border rendering
                    if(b->flags & UI_BoxFlag_Debug)
                    {
                        R_Rect2D_Inst *inst = dr_rect(b->rect, v4f32(1*box->pref_size[Axis2_X].strictness, 0, 1, 0.25f), 0, 1.f, 0);
                        MemoryCopyArray(inst->corner_radii, b_corner_radii);
                    }

                    // draw sides
                    if(b->flags & (UI_BoxFlag_DrawSideTop|UI_BoxFlag_DrawSideBottom|UI_BoxFlag_DrawSideLeft|UI_BoxFlag_DrawSideRight))
                    {
                        Vec4f32 border_color = b->border_color;
                        Rng2f32 r = b->rect;
                        f32 half_thickness = 1.f;
                        f32 softness = 0.f;
                        if(b->flags & UI_BoxFlag_DrawSideTop)
                        {
                            dr_rect(r2f32p(r.x0, r.y0, r.x1, r.y0+2*half_thickness), border_color, 0, 0, softness);
                        }
                        if(b->flags & UI_BoxFlag_DrawSideBottom)
                        {
                            dr_rect(r2f32p(r.x0, r.y1-2*half_thickness, r.x1, r.y1), border_color, 0, 0, softness);
                        }
                        if(b->flags & UI_BoxFlag_DrawSideLeft)
                        {
                            dr_rect(r2f32p(r.x0, r.y0, r.x0+2*half_thickness, r.y1), border_color, 0, 0, softness);
                        }
                        if(b->flags & UI_BoxFlag_DrawSideRight)
                        {
                            dr_rect(r2f32p(r.x1-2*half_thickness, r.y0, r.x1, r.y1), border_color, 0, 0, softness);
                        }
                    }

                    // draw focus overlay
                    if(b->flags & UI_BoxFlag_Clickable && !(b->flags & UI_BoxFlag_DisableFocusOverlay) && b->focus_hot_t > 0.01f)
                    {
                        String8 extras[] = {str8_lit("focus"), str8_lit("overlay")};
                        String8_Array extras_array = {extras, ArrayCount(extras)};
                        Vec4f32 color = ui_color_from_tags_key_extras(b->tags_key, extras_array);
                        color.w *= b->focus_hot_t;
                        R_Rect2D_Inst *inst = dr_rect(b->rect, color, 0, 0, 0.f);
                        MemoryCopyArray(inst->corner_radii, b_corner_radii);
                    }
          
                    // rjf: draw focus border
                    if(b->flags & UI_BoxFlag_Clickable && !(b->flags & UI_BoxFlag_DisableFocusBorder) && b->focus_active_t > 0.01f)
                    {
                        Rng2f32 rect = b->rect;
                        if(b->flags & UI_BoxFlag_Floating)
                        {
                            rect = pad_2f32(rect, 1.f);
                            rect = intersect_2f32(window_rect, rect);
                        }
                        String8 extras[] = {str8_lit("focus"), str8_lit("border")};
                        String8_Array extras_array = {extras, ArrayCount(extras)};
                        Vec4f32 color = ui_color_from_tags_key_extras(b->tags_key, extras_array);
                        color.w *= b->focus_active_t;
                        R_Rect2D_Inst *inst = dr_rect(rect, color, 0, 1.f, border_softness*1.f);
                        MemoryCopyArray(inst->corner_radii, b_corner_radii);
                    }

                    // disabled overlay
                    if(b->disabled_t >= 0.005f)
                    {
                        Vec4f32 disabled_overlay_color = v4f32(base_background_color.x, base_background_color.y, base_background_color.z, b->disabled_t*0.3f);
                        R_Rect2D_Inst *inst = dr_rect(b->rect, disabled_overlay_color, 0, 0, 1);
                        MemoryCopyArray(inst->corner_radii, b_corner_radii);
                    }

                    // pop transparency
                    if(b->transparency != 0)
                    {
                        dr_pop_transparency();
                    }
                }
            }

            // next
            box = rec.next;
        }
    }
    
    r_begin_frame();
    r_window_begin_frame(ti_state->os_window, ti_state->r_window);
    dr_submit_bucket(ti_state->os_window, ti_state->r_window, ti_state->draw_bucket);
    r_window_end_frame(ti_state->os_window, ti_state->r_window);
    r_end_frame();
    
    ProfEnd();
}
