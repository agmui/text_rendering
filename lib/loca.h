//
// Created by agmui on 1/31/26.
//

#ifndef TEXT_RENDERING_LOCA_H
#define TEXT_RENDERING_LOCA_H

#include "table_def.h"
#include "head.h"
#include <stdint.h>

uint32_t *parse_loca(table_metadata *local_metadata, FILE *ttf_file, head_table_t *head_table, uint16_t num_glyphs);

void free_loca(uint32_t *loca);

#endif //TEXT_RENDERING_LOCA_H
