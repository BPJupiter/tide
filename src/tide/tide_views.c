////////////////////
// Watch View Functions

// cell building
internal u64
ti_id_from_watch_cell(TI_Watch_Cell *cell)
{
    u64 result = 5381;
    result = u64_hash_from_seed_str8(result, str8_struct(&cell->kind));
    result = u64_hash_from_seed_str8(result, str8_struct(&cell->index));
    if(cell->index != 0)
    {
        result = u64_hash_from_seed_str8(result, str8_struct(&cell->default_pct));
    }
    return result;
}

// watch view points <-> table coordinates
internal bool32
ti_watch_pt_match(TI_Watch_Pt a, TI_Watch_Pt b)
{
    return (ti_viz_key_match(a.parent_key, b.parent_key) &&
            ti_viz_key_match(a.key, b.key) &&
            a.cell_id == b.cell_id);
}

internal TI_Watch_Pt
ti_watch_pt_from_table(TI_Viz_Block_Range_List *block_ranges, Vec2s64 table)
{
    TI_Watch_Pt pt = {0};
    {
        Temp scratch = scratch_begin(0, 0);
        TI_Viz_Row *row = ti_viz_row_from_num(scratch.arena, ti_view_viz_view(), block_ranges, (u64)table.y);
        TI_Watch_Row_Info row_info = ti_watch_row_info_from_row(scratch.arena, row);
        {
            s64 x = 0;
            for(TI_Watch_Cell *cell = row_info.cells.first; cell != 0; cell = cell->next, x += 1)
            {
                if(x == table.x)
                {
                    pt.cell_id = ti_id_from_watch_cell(cell);
                    break;
                }
            }
        }
        pt.key = row->key;
        pt.parent_key = row->block->key;
        scratch_end(scratch);
    }
    return pt;
}

internal Vec2s64
ti_table_from_watch_pt(TI_Viz_Block_Range_List *block_ranges, TI_Watch_Pt pt)
{
    Vec2s64 table = {0};
    {
        Temp scratch = scratch_begin(0, 0);
        u64 num = ti_viz_num_from_key(block_ranges, pt.key);
        TI_Viz_Row *row = ti_viz_row_from_num(scratch.arena, ti_view_viz_view(), block_ranges, num);
        TI_Watch_Row_Info row_info = ti_watch_row_info_from_row(scratch.arena, row);
        table.x = 0;
        {
            s64 x = 0;
            for(TI_Watch_Cell *cell = row_info.cells.first; cell != 0; cell = cell->next, x += 1)
            {
                u64 cell_id = ti_id_from_watch_cell(cell);
                if(cell_id == pt.cell_id)
                {
                    table.x = x;
                    break;
                }
            }
        }
        table.y = (s64)num;
        scratch_end(scratch);
    }
    return table;
}


// row -> info
internal TI_Watch_Row_Info
ti_watch_row_info_from_row(Arena *arena, TI_Viz_Row *row)
{
    TI_Watch_Row_Info info =
    {
        .can_expand       = ti_viz_row_is_expandable(row),
        .group_cfg_parent = &cfg_nil_node,
        .group_cfg_child  = &cfg_nil_node,
        .view_ui_rule     = &ti_nil_view_ui_rule,
    };

    // @todo

    return info;
}

// row * cell -> info
internal TI_Watch_Row_Cell_Info
ti_info_from_watch_row_cell(Arena *arena, TI_Viz_Row *row, TI_VizStringFlags string_flags, TI_Watch_Row_Info *row_info, TI_Watch_Cell *cell, FNT_Tag font, f32 font_size, f32 max_size_px)
{
    Temp scratch = scratch_begin(&arena, 1);
    TI_Watch_Row_Cell_Info result =
    {
        .flags = cell->flags,
        .view_ui_rule = &ti_nil_view_ui_rule,
        .cfg = &cfg_nil_node,
    };

    // @todo

    scratch_end(scratch);
    return result;
}

// cell -> fill registers via context
internal TI_RegSlot
ti_regs_fill_slot_from_cell_ctx(String8 root_ctx_expr, TI_Viz_Row *row)
{
    TI_RegSlot ctx_filled_reg_slot = TI_RegSlot_Null;
    // @todo
    return ctx_filled_reg_slot;
}


// table coordinates -> text edit state
internal TI_Watch_View_Text_Edit_State *
ti_watch_view_text_edit_state_from_pt(TI_Watch_View_State *wv, TI_Watch_Pt pt)
{
    TI_Watch_View_Text_Edit_State *result = &wv->dummy_text_edit_state;
    if(wv->text_edit_state_slots_count != 0 && wv->text_editing != 0)
    {
        u64 hash = ti_viz_hash_from_key(pt.key);
        u64 slot_idx = hash%wv->text_edit_state_slots_count;
        for(TI_Watch_View_Text_Edit_State *s = wv->text_edit_state_slots[slot_idx]; s != 0; s = s->pt_hash_next)
        {
            if(ti_watch_pt_match(pt, s->pt))
            {
                result = s;
                break;
            }
        }
    }
    return result;
}

/////////////////////
// null @view_hook_impl

TI_VIEW_UI_FUNCTION_DEF(null) {}

////////////////////
// text @view_hook_impl

TI_VIEW_UI_FUNCTION_DEF(text)
{
}

////////////////////
// worldmap @view_hook_impl

typedef struct TI_World_Map_View_State TI_World_Map_View_State;
struct TI_World_Map_View_State
{
    f32 center_x;
    f32 center_y;
    f32 distance;
};

typedef struct TI_World_Map_Box_Draw_Data TI_World_Map_Box_Draw_Data;
struct TI_World_Map_Box_Draw_Data
{
    f32 center_x;
    f32 center_y;
    f32 distance;
    R_Handle vertex_buffer;
    R_Handle index_buffer;
    R_Handle texture;
};

internal UI_BOX_CUSTOM_DRAW(ti_world_map_box_draw)
{
    TI_World_Map_Box_Draw_Data *draw_data = (TI_World_Map_Box_Draw_Data *)user_data;

    // get clip
    Rng2f32 clip = box->rect;
    for (UI_Box *b = box->parent; !ui_box_is_nil(b); b = b->parent)
    {
        if (b->flags & UI_BoxFlag_Clip)
        {
            clip = intersect_2f32(b->rect, clip);
        }
    }

    // eye/target
    Vec3f32 target = {draw_data->center_x, draw_data->center_y, 0.f};
    Vec3f32 eye = v3f32(draw_data->center_x, draw_data->center_y, draw_data->distance);
    Vec3f32 up = v3f32(0.f, 1.f, 0.f);

    Vec2f32 box_dim = dim_2f32(box->rect);
    R_Pass_Params_Geo3D *pass = dr_geo3d_begin(box->rect,
                                               make_look_at_4x4f32(eye, target, up),
                                               make_perspective_4x4f32(0.25, box_dim.x/box_dim.y, 1.f, 4000.f));
    pass->clip = clip;
    dr_mesh(draw_data->vertex_buffer,
            draw_data->index_buffer,
            R_GeoTopologyKind_Triangles,
            R_GeoVertexFlag_TexCoord|R_GeoVertexFlag_Normals|R_GeoVertexFlag_RGB,
            draw_data->texture,
            mat_4x4f32(1.f));
}

TI_VIEW_UI_FUNCTION_DEF(worldmap)
{
   String8 vtx = ti_map_vertex_bytes;
   String8 idx = ti_map_index_bytes;

   Temp scratch = scratch_begin(0, 0);
   Access *access = access_open();
   TI_World_Map_View_State *state = ti_view_state(TI_World_Map_View_State);

   ///////////////////
   // unpack parameters
   //
   f32 center_x_target  = ti_view_setting_f32_from_name(str8_lit("center_x"));
   f32 center_y_target  = ti_view_setting_f32_from_name(str8_lit("center_y"));
   f32 distance_target  = ti_view_setting_f32_from_name(str8_lit("distance"));

   //////////////////
   // do first-time camera initialization, if needed
   if (distance_target == 0)
   {
       center_x_target = 500.f;
       center_y_target = 500.f;
       distance_target = 600.f;
   }
   if (state->distance == 0)
   {
       state->center_x = center_x_target;
       state->center_y = center_y_target;
       state->distance = distance_target;
   }

   // animate camera
   {
       f32 fast_rate = 1 - pow_f32(2, (-60.f * ti_state->frame_dt));
       f32 slow_rate = 1 - pow_f32(2, (-30.f * ti_state->frame_dt));
       state->center_x += (center_x_target - state->center_x) * fast_rate;
       state->center_y += (center_y_target - state->center_y) * fast_rate;
       state->distance += (distance_target - state->distance) * slow_rate;
       if (abs_f32(state->center_x - center_x_target) > 0.01f ||
           abs_f32(state->center_y - center_y_target) > 0.01f ||
           abs_f32(state->distance - distance_target) > 0.01f)
       {
           ti_request_frame();
       }
   }

   //////////////
   // build
   //
   if (!r_handle_match(ti_state->world_map_index_buffer, r_handle_zero())
       && !r_handle_match(ti_state->world_map_vertex_buffer, r_handle_zero()))
   {
       Vec2f32 dim = dim_2f32(rect);
       UI_Box *box = &ui_nil_box;
       UI_FixedSize(dim)
       {
           box = ui_build_box_from_stringf(UI_BoxFlag_DrawBorder|
                                           UI_BoxFlag_DrawBackground|
                                           UI_BoxFlag_Clickable|
                                           UI_BoxFlag_Scroll,
                                           "geo_box");
       }
       UI_Signal sig = ui_signal_from_box(box);
       if(ui_dragging(sig))
       {
           if(ui_pressed(sig))
           {
               ti_cmd(TI_CmdKind_FocusPanel);
               Vec2f32 data = v2f32(center_x_target, center_y_target);
               ui_store_drag_struct(&data);
           }
           Vec2f32 drag_delta       = ui_drag_delta();
           Vec2f32 drag_start_delta = *ui_get_drag_struct(Vec2f32);
           f32 visible_height  = 2.f * distance_target * tan_f32(0.25 * 0.5f);
           f32 world_units_per_pixel = visible_height / dim.y;
           center_x_target   = drag_start_delta.x + drag_delta.x * world_units_per_pixel;
           center_y_target   = drag_start_delta.y + drag_delta.y * world_units_per_pixel;
       }
       distance_target *= pow_f32(1.1f, sig.scroll.y);
       distance_target = Clamp(5.f, distance_target, 2000.f);
       TI_World_Map_Box_Draw_Data *draw_data = push_array(ui_build_arena(), TI_World_Map_Box_Draw_Data, 1);
       draw_data->center_x   = state->center_x;
       draw_data->center_y   = state->center_y;
       draw_data->distance   = state->distance;
       draw_data->vertex_buffer = ti_state->world_map_vertex_buffer;
       draw_data->index_buffer  = ti_state->world_map_index_buffer;
       draw_data->texture       = ti_state->world_map_texture;
       ui_box_equip_custom_draw(box, ti_world_map_box_draw, draw_data);
   }

   ///////////////////
   // commit parameters
   //
   ti_store_view_param_f32(str8_lit("center_x"),   center_x_target);
   ti_store_view_param_f32(str8_lit("center_y"),   center_y_target);
   ti_store_view_param_f32(str8_lit("distance"),   distance_target);

   access_close(access);
   scratch_end(scratch);
}
