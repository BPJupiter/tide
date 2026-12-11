
internal TI_Query_Eval_List ti_query_evals_from_string(Arena *arena, String8 string)
{
    TI_Query_Eval_List out = {0};
#if 0
    Temp scratch = scratch_begin(&arena, 1);
    String8_List parts = str8_split(scratch.arena, string, (u8 *)",", 1, 0);
    for (String8_Node *n = parts.first; n != 0; n = n->next)
    {
        String8 p = str8_skip_chop_whitespace(n->string);
        u64 colon = str8_find_needle(p, 0, s(":"), 0);
        if (colon >= p.size) { continue; }
        String8 qual = str8_prefix(p, colon);
        String8 arg = str8_skip(p, colon+1);
        if (arg.size >= 2 && arg.str[0] == '"')
        {
            arg = raw_from_escaped_str8(scratch.arena, str8_substr(arg, r1u64(1, arg.size-1)));
        }
        // folder listing
        if (str8_match(qual, str8_lit("folder"), 0))
        {
            String8 folder_path = arg;
            String8 local_filter = filter;
            u64 folder_pos = str8_find_needle(filter, 0, folder_path, StringMatchFlag_CaseInsensitive|StringMatchFlag_SlashInsensitive);

            if (folder_pos < filter.size)
            {
                local_filter = str8_skip_chop_slashes(str8_skip(filter, folder_pos + folder_path.size));
            }
            else
            {
                MemoryZeroStruct(&local_filter);
            }

            // folders, then files
            for EachIndex(pass, 2)
            {
                File_Iter *iter = file_iter_begin(scratch.arena, folder_path, 0);
                for (File_Info info = {0}; file_iter_next(scratch.arena, iter, &info);)
                {
                    bool32 is_folder = !!(info.props.flags & FilePropertyFlag_IsFolder);
                    if (is_folder != (pass == 0))
                    {
                        continue;
                    }
                    Fuzzy_Match_Range_List m = fuzzy_match_find(scratch.arena, local_filter, info.name);
                    if (m.count != m.needle_part_count)
                    {
                        continue;
                    }
                    TI_Query_Eval *item = push_array(arena, TI_Query_Eval, 1);
                    item->display = str8_copy(arena, info.name);
                    item->value = str8f(arena, "%S%s%S", folder_path,
                                        folder_path.size != 0 ? "/" : "", info.name);
                    item->icon = is_folder ? TI_IconKind_FolderClosedFilled : TI_IconKind_FileOutline;
                    SLLQueuePush(out.first, out.last, item);
                    out.count += 1;
                }
                file_iter_end(iter);
            }
        }
        else if (str8_match(qual, str8_lit("query"), 0))
        {
            // command palette
            if (str8_match(arg, str8_lit("commands"), 0) ||
                str8_match(str8_postfix(arg, 9), str8_lit("_commands"), 0))
            {
                String8 collection_filter_tag = str8f(scratch.arena, "{%S}", arg);
                for EachNonZeroEnumVal(TI_CmdKind, k)
                {
                    TI_Cmd_Kind_Info *info = &ti_cmd_kind_info_table[k];
                    bool32 show = ((str8_match(arg, str8_lit("commands"), 0) && info->flags & TI_CmdKindFlag_ListInUI) ||
                                   (str8_find_needle(info->filter_tags, 0, collection_filter_tag, 0) < info->filter_tags.size));
                    if (!show)
                    {
                        continue;
                    }
                    String8 display_name = ti_display_from_code_name(info->string);
                    Fuzzy_Match_Range_List nm = fuzzy_match_find(scratch.arena, filter, display_name);
                    Fuzzy_Match_Range_List dm = fuzzy_match_find(scratch.arena, filter, info->description);
                    Fuzzy_Match_Range_List tm = fuzzy_match_find(scratch.arena, filter, info->search_tags);
                    bool32 binding_ok = false;
                    CFG_Key_Map_Node_Ptr_List bindings = cfg_key_map_node_ptr_list_from_name(scratch.arena, ti_state->key_map, info->string);
                    for (CFG_Key_Map_Node_Ptr *n = bindings.first; n != 0; n = n->next)
                    {
                        String8 text = wm_string_from_modifiers_key(scratch.arena, n->v->binding.modifiers, n->v->binding.key);
                        Fuzzy_Match_Range_List bm = fuzzy_match_find(scratch.arena, filter, text);
                        if (bm.count == bm.needle_part_count)
                        {
                            binding_ok = 1;
                            break;
                        }
                    }
                    if (nm.count == nm.needle_part_count ||
                        dm.count == dm.needle_part_count ||
                        tm.count == tm.needle_part_count ||
                        binding_ok)
                    {
                        TI_Query_Eval *item = push_array(arena, TI_Query_Eval, 1);
                        item->display = display_name;
                        item->value = info->string;
                        item->icon = ti_icon_kind_from_code_name(info->string);
                        SLLQueuePush(out.first, out.last, item);
                        out.count += 1;
                    }
                }
            }
            // cfg collections
            else
            {
                String8 cfg_name = ti_singular_from_code_name_plural(arg);
                if (cfg_name.size == 0)
                {
                    cfg_name = arg;
                }
                // collection commands, from cfg schema
                MD_Node_Ptr_List schemas = cfg_schemas_from_name(scratch.arena, ti_state->cfg_schema_table, cfg_name);
                for (MD_Node_Ptr_Node *n = schemas.first; n != 0; n = n->next)
                {
                    MD_Node *root = md_tag_from_string(n->v, str8_lit("collection_commands"), 0);
                    for MD_EachNode(cmd, root->first)
                    {
                        TI_Query_Eval *item = push_array(arena, TI_Query_Eval, 1);
                        item->display = ti_display_from_code_name(cmd->string);
                        item->value = cmd->string;
                        item->icon = ti_icon_kind_from_code_name(cmd->string);
                        SLLQueuePush(out.first, out.last, item);
                        out.count += 1;
                    }
                }

                CFG_Node_Ptr_List cfgs = cfg_node_top_level_list_from_string(scratch.arena, cfg_name);
                for EachNode(n, CFG_Node_Ptr_Node, cfgs.first)
                {
                    if (ti_cfg_is_project_filtered(n->v))
                    {
                        continue;
                    }
                    DR_FStr_List fstrs = ti_title_fstrs_from_cfg(scratch.arena, n->v, 1);
                    String8 title = dr_string_from_fstrs(scratch.arena, &fstrs);
                    if (filter.size != 0)
                    {
                        Fuzzy_Match_Range_List m = fuzzy_match_find(scratch.arena, filter, title);
                        if (m.count != m.needle_part_count)
                        {
                            continue;
                        }
                        TI_Query_Eval *item = push_array(arena, TI_Query_Eval, 1);
                        item->display = str8_copy(arena, title);
                        item->cfg = n->v->id;
                        item->value = str8f(arena, "$%I64x", n->v->id);
                        item->icon = ti_icon_kind_from_code_name(cfg_name);
                        SLLQueuePush(out.first, out.last, item);
                        out.count += 1;
                    }
                }
            }
        }
    }
    scratch_end(scratch);
#endif
    return out;
}

#if 0
internal bool32 ti_query_item_is_cmd(TI_Query_Item *item)
{
    return (item->cfg == 0 &&
            item->icon != TI_IconKind_FileOutline &&
            item->icon != TI_IconKind_FolderClosedFilled &&
            ti_cmd_kind_from_string(item->value) != TI_CmdKind_Null);
}

internal bool32 ti_query_item_complete(String8 cmd_name, TI_Query_Item *item)
{
    bool32 did_cmd = 1;
    if (item->icon == TI_IconKind_FolderClosedFilled)
    {
        ti_cmd(TI_CmdKind_UpdateQuery, .string = str8f(ti_frame_arena(), "%S/", item->value));
    }
    else if (cmd_name.size != 0)
    {
        TI_Cmd_Kind_Info *query_info = ti_cmd_kind_info_from_string(cmd_name);
        TI_RegsScope()
        {
            ti_regs_fill_slot_from_string(query_info->query.slot, str8_zero(), item->value);
            ti_cmd(TI_CmdKind_CompleteQuery);
        }
    }
    else if (ti_query_item_is_cmd(item))
    {
        TI_Cmd_Kind_Info *info = ti_cmd_kind_info_from_string(item->value);
        if (!(info->query.flags & TI_QueryFlag_Required))
        {
            ti_push_cmd(item->value, ti_regs());
        }
        else
        {
            ti_cmd(TI_CmdKind_RunCommand, .cmd_name = item->value);
        }
        ti_cmd(TI_CmdKind_CompleteQuery);
    }
    else
    {
        did_cmd = 0;
    }
    return did_cmd;
}
#endif

/////////////////////
// Key Functions

internal TI_Viz_Key
ti_viz_key_make(u64 parent_hash, u64 child_id)
{
    TI_Viz_Key key = {0};
    {
        key.parent_hash = parent_hash;
        key.child_id = child_id;
    }
    return key;
}

internal TI_Viz_Key
ti_viz_key_zero(void)
{
    TI_Viz_Key key = {0};
    return key;
}

internal TI_Viz_Key
ti_viz_key_root(void)
{
    TI_Viz_Key root = ti_viz_key_make(5381, 1);
    return root;
}

internal bool32
ti_viz_key_match(TI_Viz_Key a, TI_Viz_Key b)
{
    bool32 result = MemoryMatchStruct(&a, &b);
    return result;
}

internal u64
ti_viz_hash_from_seed_string(u64 seed, String8 string)
{
    u64 result = u64_hash_from_seed_str8(seed, string);
    return result;
}

internal u64
ti_viz_hash_from_key(TI_Viz_Key key)
{
    u64 data[] =
    {
        key.child_id,
    };
    u64 hash = ti_viz_hash_from_seed_string(key.parent_hash, str8((u8 *)data, sizeof(data)));
    return hash;
}


/////////////////////
// View Functions

// creation/deletion
internal TI_Viz_View *
ti_viz_view_alloc(void)
{
    Arena *arena = arena_alloc();
    TI_Viz_View *view = push_array(arena, TI_Viz_View, 1);
    view->arena = arena;
    view->expand_slots_count = 256;
    view->expand_slots = push_array(arena, TI_Viz_Expand_Slot, view->expand_slots_count);
    return view;
}

internal void
ti_viz_view_release(TI_Viz_View *view)
{
    arena_release(view->arena);
}

// lookups/mutations
internal TI_Viz_Expand_Node *
ti_viz_expand_node_from_key(TI_Viz_View *view, TI_Viz_Key key)
{
    u64 hash = ti_viz_hash_from_key(key);
    u64 slot_idx = hash%view->expand_slots_count;
    TI_Viz_Expand_Slot *slot = &view->expand_slots[slot_idx];
    TI_Viz_Expand_Node *node = 0;
    for(TI_Viz_Expand_Node *n = slot->first; n != 0; n = n->hash_next)
    {
        if(ti_viz_key_match(n->key, key))
        {
            node = n;
            break;
        }
    }
    return node;
}

internal bool32
ti_viz_expansion_from_key(TI_Viz_View *view, TI_Viz_Key key)
{
    TI_Viz_Expand_Node *node = ti_viz_expand_node_from_key(view, key);
    return (node != 0 && node->expanded);
}

internal void
ti_viz_key_set_expansion(TI_Viz_View *view, TI_Viz_Key parent_key, TI_Viz_Key key, bool32 expanded)
{
    // rjf: map keys => nodes
    TI_Viz_Expand_Node *parent_node = ti_viz_expand_node_from_key(view, parent_key);
    TI_Viz_Expand_Node *node = ti_viz_expand_node_from_key(view, key);
  
    // rjf: make node if we don't have one, and we need one
    if(node == 0 && expanded)
    {
        node = view->free_expand_node;
        if(node != 0)
        {
            SLLStackPop(view->free_expand_node);
            MemoryZeroStruct(node);
        }
        else
        {
            node = push_array(view->arena, TI_Viz_Expand_Node, 1);
        }
    
        // rjf: link into table
        u64 hash = ti_viz_hash_from_key(key);
        u64 slot = hash % view->expand_slots_count;
        DLLPushBack_NP(view->expand_slots[slot].first, view->expand_slots[slot].last, node, hash_next, hash_prev);
        
        // rjf: link into parent
        if(parent_node != 0)
        {
            TI_Viz_Expand_Node *prev = 0;
            for(TI_Viz_Expand_Node *n = parent_node->first; n != 0; n = n->next)
            {
                if(n->key.child_id < key.child_id)
                {
                    prev = n;
                }
                else
                {
                    break;
                }
            }
            DLLInsert_NP(parent_node->first, parent_node->last, prev, node, next, prev);
            node->parent = parent_node;
        }
    }
    
    // rjf: fill
    if(node != 0)
    {
        node->key = key;
        node->expanded = expanded;
    }
    
    // rjf: unlink node & free if we don't need it anymore
    if(expanded == 0 && node != 0 && node->first == 0)
    {
        // rjf: unlink from table
        u64 hash = ti_viz_hash_from_key(key);
        u64 slot = hash % view->expand_slots_count;
        DLLRemove_NP(view->expand_slots[slot].first, view->expand_slots[slot].last, node, hash_next, hash_prev);
        
        // rjf: unlink from tree
        if(parent_node != 0)
        {
            DLLRemove_NP(parent_node->first, parent_node->last, node, next, prev);
        }
        
        // rjf: free
        SLLStackPush(view->free_expand_node, node);
    }
}

/////////////////////
// Block Building

internal TI_Viz_Block_Tree
ti_viz_block_tree_from_eval_list(Arena *arena, TI_Viz_View *view, String8 filter, TI_Query_Eval_List evals)
{
    ProfBeginFunction();
    TI_Viz_Block_Tree tree = {&ti_viz_nil_block};
    // todo
    ProfEnd();
    return tree;
}

internal u64
ti_viz_depth_from_block(TI_Viz_Block *block)
{
    u64 depth = 0;
    for(TI_Viz_Block *b = block->parent; b != &ti_viz_nil_block; b = b->parent)
    {
        depth += 1;
    }
    return depth;
}

////////////////////
// Block Coordinate Spaces

internal u64
ti_viz_block_id_from_num(TI_Viz_Block *block, u64 num)
{
    u64 result = 0; // @todo
    return result;
}

internal u64
ti_viz_block_num_from_id(TI_Viz_Block *block, u64 id)
{
    u64 result = 0; // @todo
    return result;
}

internal TI_Viz_Block_Range_List
ti_viz_block_range_list_from_tree(Arena *arena, TI_Viz_Block_Tree *block_tree)
{
    TI_Viz_Block_Range_List list = {0};
    {
        Temp scratch = scratch_begin(&arena, 1);
        typedef struct Block_Task Block_Task;
        struct Block_Task
        {
            Block_Task *next;
            TI_Viz_Block *block;
            TI_Viz_Block *next_child;
            Rng1u64 block_relative_range;
        };
        Block_Task start_task = {0, block_tree->root, block_tree->root->first, r1u64(0, block_tree->root->row_count)};
        for(Block_Task *t = &start_task; t != 0; t = t->next)
        {
            // rjf: get block-relative range, truncated by split position of next child
            Rng1u64 block_relative_range = t->block_relative_range;
            if(t->next_child != &ti_viz_nil_block)
            {
                block_relative_range.max = t->next_child->split_relative_idx+1;
            }
            u64 block_num_visual_rows = dim_1u64(block_relative_range);
      
            // rjf: generate range node 
            if(block_num_visual_rows != 0)
            {
                TI_Viz_Block_Range_Node *n = push_array(arena, TI_Viz_Block_Range_Node, 1);
                n->v.block = t->block;
                n->v.range = block_relative_range;
                SLLQueuePush(list.first, list.last, n);
                list.count += 1;
            }
      
            // rjf: generate task for child, + for post-child parts of this block
            if(t->next_child != &ti_viz_nil_block)
            {
                // rjf: generate task for child - do *before* remainder (descend block tree depth first)
                Block_Task *child_task = push_array(scratch.arena, Block_Task, 1);
                child_task->next = t->next;
                t->next = child_task;
                child_task->block = t->next_child;
                child_task->next_child = t->next_child->first;
                child_task->block_relative_range = r1u64(0, t->next_child->row_count);
        
                // rjf: generate task for post-child rows, if any, after children
                Rng1u64 remainder_range = r1u64(t->next_child->split_relative_idx+1, t->block_relative_range.max);
                if(remainder_range.max >= remainder_range.min)
                {
                    Block_Task *remainder_task = push_array(scratch.arena, Block_Task, 1);
                    remainder_task->next = child_task->next;
                    child_task->next = remainder_task;
                    remainder_task->block = t->block;
                    remainder_task->next_child = t->next_child->next;
                    remainder_task->block_relative_range = remainder_range;
                }
            }
        }
        scratch_end(scratch);
    }
    return list;
}

internal u64
ti_viz_num_from_key(TI_Viz_Block_Range_List *block_ranges, TI_Viz_Key key)
{
    u64 result = 0;
    u64 base_num = 1;
    for(TI_Viz_Block_Range_Node *n = block_ranges->first; n != 0; n = n->next)
    {
        u64 hash = ti_viz_hash_from_key(n->v.block->key);
        if(hash == key.parent_hash)
        {
            u64 relative_num = ti_viz_block_num_from_id(n->v.block, key.child_id);
            Rng1u64 num_range = r1u64(n->v.range.min, n->v.block->viz_expand_info.single_item ? (n->v.range.min+1) : n->v.range.max);
            if(contains_1u64(num_range, relative_num-1))
            {
                result = base_num + (relative_num - 1 - n->v.range.min);
                break;
            }
        }
        base_num += n->v.block->viz_expand_info.single_item ? 1 : dim_1u64(n->v.range);
    }
    return result;
}

internal u64
ti_viz_vnum_from_num(TI_Viz_Block_Range_List *block_ranges, u64 num)
{
    u64 vnum = 0;
    {
        u64 base_vnum = 1;
        u64 base_num = 1;
        for(TI_Viz_Block_Range_Node *n = block_ranges->first; n != 0; n = n->next)
        {
            u64 next_base_num = base_num + (n->v.block->viz_expand_info.single_item ? 1 : dim_1u64(n->v.range));
            if(base_num <= num && num < next_base_num)
            {
                u64 relative_vnum = (n->v.block->viz_expand_info.single_item ? 0 : (num - base_num));
                vnum = base_vnum + relative_vnum;
                break;
            }
            base_num = next_base_num;
            base_vnum += dim_1u64(n->v.range);
        }
        if(vnum == 0)
        {
            vnum = base_vnum;
        }
    }
    return vnum;
}

////////////////////
// Row Building

internal TI_Viz_Windowed_Row_List
ti_viz_windowed_row_list_from_block_range_list(Arena *arena, TI_Viz_View *viz_view, TI_Viz_Block_Range_List *block_ranges, Rng1u64 vnum_range)
{
    TI_Viz_Windowed_Row_List rows = {0};
#if 0 // @TODO
    {
        u64 base_vnum = 1;
        for(TI_Viz_Block_Range_Node *n = block_ranges->first; n != 0; n = n->next)
        {
            // unpack this block/range pair
            Rng1u64 block_relative_range = n->v.range;
            u64 block_num_visual_rows = dim_1u64(block_relative_range);
            Rng1u64 block_global_range = r1u64(base_vnum, base_vnum + block_num_visual_rows);
            String8 block_filter = n->v.block->filter;

            // get skip/chop of global range
            u64 num_skipped = 0;
            u64 num_chopped = 0;
            {
                if(vnum_range.min > block_global_range.min)
                {
                    num_skipped = (vnum_range.min - block_global_range.min);
                    num_skipped = Min(num_skipped, block_num_visual_rows);
                }
                if(vnum_range.max < block_global_range.max)
                {
                    num_chopped = (block_global_range.max - vnum_range.max);
                    num_chopped = Max(num_chopped, block_num_visual_rows);
                }
            }

            // get block-relative *windowed* range
            Rng1u64 block_relative_range__windowed = r1u64(block_relative_range.min + num_skipped,
                                                           block_relative_range.max - num_chopped);

            // sum & advance
            base_vnum += block_num_visual_rows;
            rows.count_before_visual += num_skipped;
            if(block_num_visual_rows != 0 && num_skipped != 0)
            {
                if(n->v.block->viz_expand_info.single_item)
                {
                    if(num_skipped >= block_num_visual_rows)
                    {
                        rows.count_before_semantic += 1;
                    }
                }
                else
                {
                    rows.count_before_semantic += num_skipped;
                }
            }

            // generate rows before splitting next child
            if(block_relative_range__windowed.max > block_relative_range__windowed.min)
            {
                // get info about expansion range
                bool32 is_standalone_row = 0;
                u64 range_exprs_count = dim_1u64(block_relative_range__windowed);
                // @TODO
            }
        }
    }
#endif 
    return rows;
}

internal TI_Viz_Row *
ti_viz_row_from_num(Arena *arena, TI_Viz_View *view, TI_Viz_Block_Range_List *block_ranges, u64 num)
{
    u64 vidx = ti_viz_vnum_from_num(block_ranges, num);
    TI_Viz_Windowed_Row_List rows = ti_viz_windowed_row_list_from_block_range_list(arena, view, block_ranges, r1u64(vidx, vidx+1));
    TI_Viz_Row *result = 0;
    if(rows.first != 0)
    {
        result = &rows.first->row;
    }
    else
    {
        result = push_array(arena, TI_Viz_Row, 1);
        result->block = &ti_viz_nil_block;
    }
    return result;
}

internal TI_Viz_Windowed_Row_List
ti_viz_rows_from_num_range(Arena *arena, TI_Viz_View *view, TI_Viz_Block_Range_List *block_ranges, Rng1u64 num_range)
{
    Rng1u64 vnum_range = r1u64(ti_viz_vnum_from_num(block_ranges, num_range.min), ti_viz_vnum_from_num(block_ranges, num_range.max)+1);
    TI_Viz_Windowed_Row_List rows = ti_viz_windowed_row_list_from_block_range_list(arena, view, block_ranges, vnum_range);
    return rows;
}

internal bool32
ti_viz_row_is_expandable(TI_Viz_Row *row)
{
    bool32 result = 0;
    if(!ti_viz_key_match(ti_viz_key_root(), row->block->key))
    {
        //result = ti_viz_eval_is_expandable(row->eval); @todo
    }
    return result;
}
