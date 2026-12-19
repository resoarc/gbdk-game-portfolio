#ifndef FIELD_MAP_RENDER_RUNTIME_H
#define FIELD_MAP_RENDER_RUNTIME_H

#include <gb/gb.h>

BANKREF_EXTERN(field_map_render_runtime_bank)

#define FIELD_STREAM_TRACE_CAPACITY 8u
#define FIELD_STREAM_TRACE_WIDTH 11u
extern UINT8 field_stream_trace_head;
extern UINT8 field_stream_trace_count;
extern UINT8 field_stream_trace_data[FIELD_STREAM_TRACE_CAPACITY][FIELD_STREAM_TRACE_WIDTH];

void field_map_render_runtime_draw(UINT8 area) BANKED;
void field_map_render_runtime_refresh_metatile(UINT8 area, UINT8 tx, UINT8 ty) BANKED;
void field_map_render_runtime_stream_band(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir) BANKED;
void field_map_render_runtime_stream_band_slice(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir, UINT8 start_index, UINT8 count) BANKED;
void field_map_render_runtime_stream_band_queue(UINT8 area, UINT8 tx, UINT8 ty, UINT8 dir) BANKED;
void field_map_render_runtime_stream_band_cancel(void) BANKED;
void field_map_render_runtime_stream_band_pump(void) BANKED;
void field_map_render_runtime_stream_band_flush(void) BANKED;
void field_map_render_runtime_stream_camera_sync(UINT8 area) BANKED;
void field_map_render_runtime_commit_camera_view(UINT8 area) BANKED;
void field_map_render_runtime_sync_player_world(void) BANKED;
void field_map_render_runtime_advance_player_world(INT8 vx, INT8 vy) BANKED;

#endif
