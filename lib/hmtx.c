//
// Created by agmui on 2/7/26.
//

#include "hmtx.h"
#include <malloc.h>

hmtx_t *parse_hmtx(table_metadata *metadata, FILE *ttf_file, uint16_t numOfLongHorMetrics, uint16_t num_glyphs) {
    hmtx_t *hmtx = malloc(sizeof(hmtx_t) + metadata->length);
    hmtx->hMetrics = (longHorMetric *) ((char *) hmtx + sizeof(hmtx_t));
    fseek(ttf_file, metadata->offset, SEEK_SET);
    fread(hmtx->hMetrics, metadata->length, 1, ttf_file);

    //    const size_t leftSideBearingLength = num_glyphs-numOfLongHorMetrics; //TODO: add assert for array bounds check
    uint16_t *hmtx_entry = (uint16_t *) hmtx->hMetrics;
    for (uint32_t i = 0; i < metadata->length / 2; ++i) {
        *hmtx_entry = swap_endianness_u16(*hmtx_entry);
        hmtx_entry++;
    }
    hmtx->leftSideBearing = (FWord *) &hmtx->hMetrics[numOfLongHorMetrics];
    return hmtx;
}

void free_hmtx(hmtx_t *hmtx) {
    free(hmtx);
}

FWord calculate_right_side_bearing(uFWord advance_width, FWord left_side_bearing, FWord xMax, FWord xMin) {
    return advance_width - (left_side_bearing + xMax - xMin);
}
