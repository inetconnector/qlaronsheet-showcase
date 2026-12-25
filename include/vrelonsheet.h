#ifndef VRELONSHEET_H
#define VRELONSHEET_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VRELONSHEET_OK 0
#define VRELONSHEET_ERR_INVALID_ARG 1
#define VRELONSHEET_ERR_PARSE 2
#define VRELONSHEET_ERR_HANDLE 3
#define VRELONSHEET_ERR_CANCELLED 4
#define VRELONSHEET_ERR_VALIDATION 5
#define VRELONSHEET_ERR_PANIC -1

/* Native Event Type IDs */
#define CS_EVT_CELL_CHANGING      1u
#define CS_EVT_CELL_CHANGED       2u
#define CS_EVT_STYLE_CHANGED      3u
#define CS_EVT_SHEET_ADDED        4u
#define CS_EVT_SHEET_RENAMED      5u
#define CS_EVT_SHEET_DELETED      6u
#define CS_EVT_BEFORE_RECALC      7u
#define CS_EVT_AFTER_RECALC       8u
#define CS_EVT_BEFORE_SAVE        9u
#define CS_EVT_AFTER_SAVE         10u
#define CS_EVT_PROPERTY_CHANGED   11u
#define CS_EVT_VALIDATION_FAILED  12u
#define CS_EVT_ROW_COL_CHANGED    13u
#define CS_EVT_UNDO_REDO          14u
#define CS_EVT_WARNING            15u

typedef struct CsBytes {
    uint8_t* ptr;
    size_t len;
} CsBytes;

/**
 * Native event callback.
 * Return 0 to continue; return non-zero to cancel/veto cancelable events
 * (CS_EVT_CELL_CHANGING, CS_EVT_BEFORE_RECALC, CS_EVT_BEFORE_SAVE, CS_EVT_VALIDATION_FAILED).
 */
typedef int (*CsEventCallback)(uint64_t handle, uint32_t event_type, const char* payload_json, void* user_data);

/* Core & Memory */
char* vrelonsheet_version(void);
void vrelonsheet_free_str(char* ptr);
void vrelonsheet_free_bytes(CsBytes buf);

/* Licensing */
int vrelonsheet_set_license_key(const char* key);
char* vrelonsheet_license_status_json(void);

/* Stateless Inspect / Validate / Convert / Render */
char* vrelonsheet_inspect_json(const uint8_t* data, size_t len);
char* vrelonsheet_validate_json(const uint8_t* data, size_t len);
int vrelonsheet_convert(const uint8_t* data, size_t len, const char* target_format, int recalc_first, CsBytes* out);
char* vrelonsheet_render_svg(const uint8_t* data, size_t len, uint32_t sheet_idx);
int vrelonsheet_render_pdf(const uint8_t* data, size_t len, CsBytes* out);
int vrelonsheet_render_png(const uint8_t* data, size_t len, uint32_t sheet_idx, uint32_t width, uint32_t height, CsBytes* out);
char* vrelonsheet_render_chart_svg(const char* spec_json);

/* Workbook Lifecycle & Event Hooks */
uint64_t vrelonsheet_wb_new(void);
uint64_t vrelonsheet_wb_open(const uint8_t* data, size_t len);
int vrelonsheet_wb_close(uint64_t handle);
int vrelonsheet_wb_set_event_callback(uint64_t handle, CsEventCallback callback, void* user_data);
int vrelonsheet_wb_clear_event_callback(uint64_t handle);

/* Workbook Properties */
char* vrelonsheet_wb_get_property(uint64_t handle, const char* key);
int vrelonsheet_wb_set_property(uint64_t handle, const char* key, const char* value);
char* vrelonsheet_wb_get_properties_json(uint64_t handle);

/* Worksheet Management & Properties */
int vrelonsheet_wb_sheet_count(uint64_t handle);
char* vrelonsheet_wb_sheet_name(uint64_t handle, uint32_t sheet_idx);
int vrelonsheet_wb_add_sheet(uint64_t handle, const char* name);
int vrelonsheet_wb_rename_sheet(uint64_t handle, uint32_t sheet_idx, const char* new_name);
int vrelonsheet_wb_delete_sheet(uint64_t handle, uint32_t sheet_idx);
int vrelonsheet_wb_clone_sheet(uint64_t handle, uint32_t sheet_idx, const char* new_name);
char* vrelonsheet_wb_get_sheet_property(uint64_t handle, uint32_t sheet_idx, const char* key);
int vrelonsheet_wb_set_sheet_property(uint64_t handle, uint32_t sheet_idx, const char* key, const char* value);

/* Row & Column Dimensions & Structure */
int vrelonsheet_wb_set_row_height(uint64_t handle, uint32_t sheet_idx, uint32_t row_0, double height_pt);
int vrelonsheet_wb_set_col_width(uint64_t handle, uint32_t sheet_idx, uint32_t col_0, double width_chars);
int vrelonsheet_wb_set_row_hidden(uint64_t handle, uint32_t sheet_idx, uint32_t row_0, int hidden);
int vrelonsheet_wb_set_col_hidden(uint64_t handle, uint32_t sheet_idx, uint32_t col_0, int hidden);
int vrelonsheet_wb_autofit_columns(uint64_t handle, uint32_t sheet_idx);
int vrelonsheet_wb_insert_rows(uint64_t handle, uint32_t sheet_idx, uint32_t at_row, uint32_t count);
int vrelonsheet_wb_delete_rows(uint64_t handle, uint32_t sheet_idx, uint32_t at_row, uint32_t count);
int vrelonsheet_wb_insert_cols(uint64_t handle, uint32_t sheet_idx, uint32_t at_col, uint32_t count);
int vrelonsheet_wb_delete_cols(uint64_t handle, uint32_t sheet_idx, uint32_t at_col, uint32_t count);

/* Cell Value, Style, Comment, Hyperlink, Merge & Range */
int vrelonsheet_wb_set_cell(uint64_t handle, uint32_t sheet_idx, const char* a1, const char* val_or_formula);
int vrelonsheet_wb_set_cell_typed(uint64_t handle, uint32_t sheet_idx, const char* a1, const char* kind, const char* value);
char* vrelonsheet_wb_get_cell(uint64_t handle, uint32_t sheet_idx, const char* a1);
char* vrelonsheet_wb_get_cell_json(uint64_t handle, uint32_t sheet_idx, const char* a1);
int vrelonsheet_wb_set_cell_style_json(uint64_t handle, uint32_t sheet_idx, const char* range_a1, const char* style_json);
int vrelonsheet_wb_set_cell_comment(uint64_t handle, uint32_t sheet_idx, const char* a1, const char* comment);
int vrelonsheet_wb_set_cell_hyperlink(uint64_t handle, uint32_t sheet_idx, const char* a1, const char* target, const char* tooltip);
int vrelonsheet_wb_merge_cells(uint64_t handle, uint32_t sheet_idx, const char* range_a1);
int vrelonsheet_wb_unmerge_cells(uint64_t handle, uint32_t sheet_idx, const char* range_a1);
int vrelonsheet_wb_clear_range(uint64_t handle, uint32_t sheet_idx, const char* range_a1);
int vrelonsheet_wb_copy_range(uint64_t handle, uint32_t src_sheet, const char* src_range_a1, uint32_t dst_sheet, const char* dst_a1);

/* Tables, AutoFilter, Sort, Validation, Conditional Formatting, Named Ranges, Pivot, Goal Seek, Templates */
int vrelonsheet_wb_add_table(uint64_t handle, uint32_t sheet_idx, const char* name, const char* range_a1, int header_row, int totals_row);
int vrelonsheet_wb_set_autofilter(uint64_t handle, uint32_t sheet_idx, const char* range_a1);
int vrelonsheet_wb_apply_autofilter(uint64_t handle, uint32_t sheet_idx, uint32_t col_rel, const char* allowed_csv);
int vrelonsheet_wb_sort_range(uint64_t handle, uint32_t sheet_idx, const char* range_a1, int has_header, uint32_t col_rel, int ascending);
int vrelonsheet_wb_add_data_validation(uint64_t handle, uint32_t sheet_idx, const char* range_a1, const char* kind, const char* formula1, const char* formula2, int allow_blank, const char* error_title, const char* error_msg);
int vrelonsheet_wb_add_conditional_format(uint64_t handle, uint32_t sheet_idx, const char* range_a1, const char* rule_type, const char* formula, const char* fill_rgb, uint32_t priority, int stop_if_true);
int vrelonsheet_wb_define_name(uint64_t handle, const char* name, const char* expr, int local_sheet_idx);
char* vrelonsheet_wb_get_defined_names_json(uint64_t handle);
char* vrelonsheet_wb_refresh_pivot_json(uint64_t handle, const char* spec_json);
int vrelonsheet_wb_goal_seek(uint64_t handle, uint32_t sheet_idx, const char* target_a1, double target_val, const char* changing_a1, double* out_solution);
int vrelonsheet_wb_add_chart(uint64_t handle, uint32_t sheet_idx, const char* kind, const char* title, const char* data_range, const char* category_range, const char* anchor_from_a1, const char* anchor_to_a1);
int vrelonsheet_wb_add_sparkline(uint64_t handle, uint32_t sheet_idx, const char* kind, const char* data_range, const char* location_a1, const char* color_rgb);
typedef int (*vrelonsheet_udf_cb)(const char* func_name, const char* args_json, char* out_buf, size_t out_cap, void* user_data);
int vrelonsheet_wb_register_udf(uint64_t handle, const char* func_name, vrelonsheet_udf_cb cb, void* user_data);
int vrelonsheet_wb_apply_template_json(uint64_t handle, const char* data_json);

/* Recalculation, Tracing, Undo/Redo, Live Rendering & Save */
int vrelonsheet_wb_recalc(uint64_t handle);
char* vrelonsheet_wb_recalc_json(uint64_t handle);
char* vrelonsheet_wb_trace_precedents_json(uint64_t handle, uint32_t sheet_idx, const char* a1);
char* vrelonsheet_wb_trace_dependents_json(uint64_t handle, uint32_t sheet_idx, const char* a1);
int vrelonsheet_wb_undo(uint64_t handle);
int vrelonsheet_wb_redo(uint64_t handle);
char* vrelonsheet_wb_render_svg(uint64_t handle, uint32_t sheet_idx);
int vrelonsheet_wb_render_pdf(uint64_t handle, CsBytes* out);
int vrelonsheet_wb_render_png(uint64_t handle, uint32_t sheet_idx, uint32_t width, uint32_t height, CsBytes* out);
int vrelonsheet_wb_save(uint64_t handle, const char* format_name, CsBytes* out);

#ifdef __cplusplus
}
#endif

#endif /* VRELONSHEET_H */
