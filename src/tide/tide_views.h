#ifndef TIDE_VIEWS_H
#define TIDE_VIEWS_H

//////////////////
// Watch View Types

typedef enum TI_WatchCellKind
{
    TI_WatchCellKind_Eval,   // an evaluation cell
    TI_WatchCellKind_ViewUI, // an arbitrary user interface, supplied by a hook
} TI_WatchCellKind;

typedef u32 TI_WatchCellFlags;
enum
{
    TI_WatchCellFlag_Expr                    = (1<<0),
    TI_WatchCellFlag_NoEval                  = (1<<1),
    TI_WatchCellFlag_Button                  = (1<<2),
    TI_WatchCellFlag_Background              = (1<<3),
    TI_WatchCellFlag_ActivateWithSingleClick = (1<<4),
    TI_WatchCellFlag_IsNonCode               = (1<<5),
    TI_WatchCellFlag_CanEdit                 = (1<<6),
    TI_WatchCellFlag_IsErrored               = (1<<7),
    TI_WatchCellFlag_Indented                = (1<<8),
};

typedef struct TI_Watch_Cell TI_Watch_Cell;
struct TI_Watch_Cell
{
    TI_Watch_Cell *next;
    TI_WatchCellKind kind;
    TI_WatchCellFlags flags;
    u64 index;
    String8 string;
    f32 default_pct;
    f32 pct;
    f32 px;
};

typedef struct TI_Watch_Cell_List TI_Watch_Cell_List;
struct TI_Watch_Cell_List
{
    TI_Watch_Cell *first;
    TI_Watch_Cell *last;
    u64 count;
    f32 pct_sum;
};

typedef struct TI_Watch_Row_Info TI_Watch_Row_Info;
struct TI_Watch_Row_Info
{
    bool32 can_expand;
    bool32 expr_is_editable;
    String8 group_cfg_name;
    CFG_Node *group_cfg_parent;
    CFG_Node *group_cfg_child;
    String8 cell_style_key;
    TI_Watch_Cell_List cells;
    TI_View_UI_Rule *view_ui_rule;
};

typedef struct TI_Watch_Row_Cell_Info TI_Watch_Row_Cell_Info;
struct TI_Watch_Row_Cell_Info
{
    TI_WatchCellFlags flags;
    CFG_Node *cfg;
    String8 cmd_name;
    String8 file_path;
    DR_FStr_List expr_fstrs;
    DR_FStr_List eval_fstrs;
    String8 description;
    String8 error_tooltip;
    String8 inheritance_tooltip;
    TI_View_UI_Rule *view_ui_rule;
};

typedef struct TI_Watch_Pt TI_Watch_Pt;
struct TI_Watch_Pt
{
    TI_Viz_Key parent_key;
    TI_Viz_Key key;
    u64 cell_id;
};

typedef struct TI_Watch_View_Text_Edit_State TI_Watch_View_Text_Edit_State;
struct TI_Watch_View_Text_Edit_State
{
    TI_Watch_View_Text_Edit_State *pt_hash_next;
    TI_Watch_Pt pt;
    u64 cursor;
    u64 mark;
    u8 input_buffer[1024];
    u64 input_size;
    u8 initial_buffer[1024];
    u64 initial_size;
};

typedef struct TI_Watch_View_State TI_Watch_View_State;
struct TI_Watch_View_State
{
    bool32 initialized;

    // filter history
    Arena *filter_arena;
    String8 last_filter;

    // table cursor info
    TI_Watch_Pt cursor;
    TI_Watch_Pt mark;
    TI_Watch_Pt next_cursor;
    TI_Watch_Pt next_mark;

    // text input state
    Arena *text_edit_arena;
    u64 text_edit_state_slots_count;
    TI_Watch_View_Text_Edit_State dummy_text_edit_state;
    TI_Watch_View_Text_Edit_State **text_edit_state_slots;
    bool32 text_editing;
};

////////////////////
// Watch View Functions

// cell building
internal u64 ti_id_from_watch_cell(TI_Watch_Cell *cell);

// watch view points <-> table coordinates
internal bool32 ti_watch_pt_match(TI_Watch_Pt a, TI_Watch_Pt b);
internal TI_Watch_Pt ti_watch_pt_from_table(TI_Viz_Block_Range_List *block_ranges, Vec2s64 table);
internal Vec2s64 ti_table_from_watch_pt(TI_Viz_Block_Range_List *block_ranges, TI_Watch_Pt pt);

// row -> info
internal TI_Watch_Row_Info ti_watch_row_info_from_row(Arena *arena, TI_Viz_Row *row);

// row * cell -> info
internal TI_Watch_Row_Cell_Info ti_info_from_watch_row_cell(Arena *arena, TI_Viz_Row *row, TI_VizStringFlags string_flags, TI_Watch_Row_Info *row_info, TI_Watch_Cell *cell, FNT_Tag font, f32 font_size, f32 max_size_px);

// cell -> fill registers via context
internal TI_RegSlot ti_regs_fill_slot_from_cell_ctx(String8 root_ctx_expr, TI_Viz_Row *row);

// table coordinates -> text edit state
internal TI_Watch_View_Text_Edit_State *ti_watch_view_text_edit_state_from_pt(TI_Watch_View_State *wv, TI_Watch_Pt pt);

////////////////
// View Hooks

// TODO: eliminate once we are predeclaring these with metacode

TI_VIEW_UI_FUNCTION_DEF(null);

TI_VIEW_UI_FUNCTION_DEF(text);
TI_VIEW_UI_FUNCTION_DEF(worldmap);

#endif // TIDE_VIEWS_H
