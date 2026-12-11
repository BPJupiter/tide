#ifndef TIDE_VIZ_H
#define TIDE_VIZ_H

/////////////////
// Query Eval

typedef struct TI_Query_Eval TI_Query_Eval;
struct TI_Query_Eval
{
    TI_Query_Eval *next;
    String8 display;
    String8 value;
    CFG_ID cfg;
    TI_IconKind icon;
};

typedef struct TI_Query_Eval_List TI_Query_Eval_List;
struct TI_Query_Eval_List
{
    TI_Query_Eval *first;
    TI_Query_Eval *last;
    u64 count;
};

//////////////////////////////////
// Key Type (Uniquely Refers to One Tree Node)

typedef struct TI_Viz_Key TI_Viz_Key;
struct TI_Viz_Key
{
    u64 parent_hash;
    u64 child_id;
};

////////////////////
// Visualisation State Type

typedef struct TI_Viz_Expand_Node TI_Viz_Expand_Node;
struct TI_Viz_Expand_Node
{
    TI_Viz_Expand_Node *hash_next;
    TI_Viz_Expand_Node *hash_prev;
    TI_Viz_Expand_Node *first;
    TI_Viz_Expand_Node *last;
    TI_Viz_Expand_Node *next;
    TI_Viz_Expand_Node *prev;
    TI_Viz_Expand_Node *parent;
    TI_Viz_Key key;
    bool32 expanded;
};

typedef struct TI_Viz_Expand_Slot TI_Viz_Expand_Slot;
struct TI_Viz_Expand_Slot
{
    TI_Viz_Expand_Node *first;
    TI_Viz_Expand_Node *last;
};

// view state bundle

typedef struct TI_Viz_View TI_Viz_View;
struct TI_Viz_View
{
    Arena *arena;
    TI_Viz_Expand_Slot *expand_slots;
    u64 expand_slots_count;
    TI_Viz_Expand_Node *free_expand_node;
};

////////////////////////
// Expansion Rule Types

typedef struct TI_Viz_Expand_Info TI_Viz_Expand_Info;
struct TI_Viz_Expand_Info
{
    void *user_data;
    u64 row_count;
    bool32 single_item; // all rows form a single "item" - a singular, but large, row
    bool32 add_new_row; // also supports 'add new row', as the final row, within 'row_count'
    bool32 rows_default_expanded;
};

/////////////////////////
// Blocks

typedef struct TI_Viz_Block TI_Viz_Block;
struct TI_Viz_Block
{
    // links
    TI_Viz_Block *first;
    TI_Viz_Block *last;
    TI_Viz_Block *next;
    TI_Viz_Block *prev;
    TI_Viz_Block *parent;

    // key
    TI_Viz_Key key;

    // split index, relative to parent's space
    u64 split_relative_idx;

    // evlauation info
    String8 string;
    String8 filter;
    TI_Viz_Expand_Info viz_expand_info;
    CFG_ID cfg;
    TI_IconKind icon;

    // expansion info
    u64 row_count;
};

typedef struct TI_Viz_Block_Tree TI_Viz_Block_Tree;
struct TI_Viz_Block_Tree
{
    TI_Viz_Block *root;
    u64 total_row_count;
    u64 total_item_count;
};

typedef struct TI_Viz_Block_Range TI_Viz_Block_Range;
struct TI_Viz_Block_Range
{
    TI_Viz_Block *block;
    Rng1u64 range;
};

typedef struct TI_Viz_Block_Range_Node TI_Viz_Block_Range_Node;
struct TI_Viz_Block_Range_Node
{
    TI_Viz_Block_Range_Node *next;
    TI_Viz_Block_Range v;
};

typedef struct TI_Viz_Block_Range_List TI_Viz_Block_Range_List;
struct TI_Viz_Block_Range_List
{
    TI_Viz_Block_Range_Node *first;
    TI_Viz_Block_Range_Node *last;
    u64 count;
};

/////////////////
// Rows

typedef struct TI_Viz_Row TI_Viz_Row;
struct TI_Viz_Row
{
    TI_Viz_Block *block;
    TI_Viz_Key key;
    u64 visual_size;
    String8 edit_string;
    String8 eval;
};

typedef struct TI_Viz_Windowed_Row_Node TI_Viz_Windowed_Row_Node;
struct TI_Viz_Windowed_Row_Node
{
    TI_Viz_Windowed_Row_Node *next;
    u64 visual_size_skipped;
    u64 visual_size_chopped;
    TI_Viz_Row row;
};

typedef struct TI_Viz_Windowed_Row_List TI_Viz_Windowed_Row_List;
struct TI_Viz_Windowed_Row_List
{
    TI_Viz_Windowed_Row_Node *first;
    TI_Viz_Windowed_Row_Node *last;
    u64 count;
    u64 count_before_visual;
    u64 count_before_semantic;
};

//////////////////////
// String Generation Types

typedef u32 TI_VizStringFlags;
enum
{
    TI_VizStringFlag_ReadOnlyDisplayRules         = (1<<0),
    TI_VizStringFlag_DisablePrettyNames           = (1<<1),
    TI_VizStringFlag_DisableAddresses             = (1<<2),
    TI_VizStringFlag_DisableStrings               = (1<<3),
    TI_VizStringFlag_DisableChars                 = (1<<4),
    TI_VizStringFlag_DisableStringQuotes          = (1<<5),
    TI_VizStringFlag_AddressesBeforeContent       = (1<<6),
    TI_VizStringFlag_DisplayAddressUnmappedStatus = (1<<7),
};

/////////////////////
// Globals

global read_only TI_Viz_Block ti_viz_nil_block =
{
    &ti_viz_nil_block,
    &ti_viz_nil_block,
    &ti_viz_nil_block,
    &ti_viz_nil_block,
    &ti_viz_nil_block,
    {0},
    0,
    {0},
    {0},
    {0},
    {0},
    0,
    0,
};

/////////////////////
// Query Evaluation

internal TI_Query_Eval_List ti_query_evals_from_string(Arena *arena, String8 string);

/////////////////////
// Key Functions

internal TI_Viz_Key ti_viz_key_make(u64 parent_hash, u64 child_id);
internal TI_Viz_Key ti_viz_key_zero(void);
internal TI_Viz_Key ti_viz_key_root(void);
internal bool32     ti_viz_key_match(TI_Viz_Key a, TI_Viz_Key b);
internal u64        ti_viz_hash_from_seed_string(u64 seed, String8 string);
internal u64        ti_viz_hash_from_key(TI_Viz_Key key);

/////////////////////
// View Functions

// creation/deletion
internal TI_Viz_View *ti_viz_view_alloc(void);
internal void ti_viz_view_release(TI_Viz_View *view);

// lookups/mutations
internal TI_Viz_Expand_Node *ti_viz_expand_node_from_key(TI_Viz_View *view, TI_Viz_Key key);
internal bool32 ti_viz_expansion_from_key(TI_Viz_View *view, TI_Viz_Key key);
internal void ti_viz_key_set_expansion(TI_Viz_View *view, TI_Viz_Key parent_key, TI_Viz_Key key, bool32 expanded);

/////////////////////
// Block Building

internal TI_Viz_Block_Tree ti_viz_block_tree_from_eval_list(Arena *arena, TI_Viz_View *view, String8 filter, TI_Query_Eval_List evals);
internal u64 ti_viz_depth_from_block(TI_Viz_Block *block);

////////////////////
// Block Coordinate Spaces

internal u64 ti_viz_block_id_from_num(TI_Viz_Block *block, u64 num);
internal u64 ti_viz_block_num_from_id(TI_Viz_Block *block, u64 id);
internal TI_Viz_Block_Range_List ti_viz_block_range_list_from_tree(Arena *arena, TI_Viz_Block_Tree *block_tree);
internal u64 ti_viz_num_from_key(TI_Viz_Block_Range_List *block_ranges, TI_Viz_Key key);
internal u64 ti_viz_vnum_from_num(TI_Viz_Block_Range_List *block_ranges, u64 num);

////////////////////
// Row Building

internal TI_Viz_Windowed_Row_List ti_viz_windowed_row_list_from_block_range_list(Arena *arena, TI_Viz_View *viz_view, TI_Viz_Block_Range_List *block_ranges, Rng1u64 vnum_range);
internal TI_Viz_Row *ti_viz_row_from_num(Arena *arena, TI_Viz_View *view, TI_Viz_Block_Range_List *block_ranges, u64 num);
internal TI_Viz_Windowed_Row_List ti_viz_rows_from_num_range(Arena *arena, TI_Viz_View *view, TI_Viz_Block_Range_List *block_ranges, Rng1u64 num_range);
internal bool32 ti_viz_row_is_expandable(TI_Viz_Row *row);

#endif // TIDE_VIZ_H
