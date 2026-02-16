//
// Created by agmui on 1/28/26.
//

#ifndef TEXT_RENDERING_GLYF_H
#define TEXT_RENDERING_GLYF_H

#include "table_def.h"
#include "hmtx.h"
#include "rendering/bezier.h"
#include <stdint.h>

#define ON_CURVE_MASK       0b00000001
#define X_SHORT_VEC_MASK    0b00000010
#define Y_SHORT_VEC_MASK    0b00000100
#define REPEAT_MASK         0b00001000
#define X_SHORT_SIGN_MASK   0b00010000
#define Y_SHORT_SIGN_MASK   0b00100000

// If set, the point is on the curve;
// Otherwise, it is off the curve.
#define ON_CURVE(b)     ((b) & ON_CURVE_MASK)

// If set, the corresponding x-coordinate is 1 byte long;
// Otherwise, the corresponding x-coordinate is 2 bytes long
#define X_SHORT_VEC(b)  (((b) & X_SHORT_VEC_MASK) >> 1)

// If set, the corresponding y-coordinate is 1 byte long;
// Otherwise, the corresponding y-coordinate is 2 bytes long
#define Y_SHORT_VEC(b)  (((b) & Y_SHORT_VEC_MASK) >> 2)

// If set, the next byte specifies the number of additional times this set of flags is to be repeated. In this way,
// the number of flags listed can be smaller than the number of points in a character.
#define REPEAT(b)       (((b) & REPEAT_MASK) >> 3)

// If the x-Short Vector bit is set, this bit describes the sign of the value,
// with a value of 1 equalling positive and a zero value negative.
// If the x-short Vector bit is not set, and this bit is set,
// then the current x-coordinate is the same as the previous x-coordinate.
// If the x-short Vector bit is not set, and this bit is not set,
// the current x-coordinate is a signed 16-bit delta vector. In this case, the delta vector is the change in x
#define X_SHORT_SIGN(b) (((b) & X_SHORT_SIGN_MASK) >> 4)

// If the y-Short Vector bit is set, this bit describes the sign of the value,
// with a value of 1 equalling positive and a zero value negative.
#define Y_SHORT_SIGN(b) (((b) & Y_SHORT_SIGN_MASK) >> 5)

typedef struct glyf_table {
    // If the number of contours is positive or zero, it is a single glyph;
    // If the number of contours less than zero, the glyph is compound
    int16_t numberOfContours;
    FWord xMin; //Minimum x for coordinate data
    FWord yMin; //Minimum y for coordinate data
    FWord xMax; //Maximum x for coordinate data
    FWord yMax; //Maximum y for coordinate data
} glyf_table_t; // TODO: idk change name to glyf_metadata?

typedef struct simple_glyf {
    uint16_t *endPtsOfContours;
    //Array of last points of each contour; n is the number of contours; array entries are point indices
    uint16_t instructionLength; //Total number of bytes needed for instructions
    uint8_t *instructions; //Array of instructions for this glyph
    uint8_t *flags; //Array of flags
    int16_t *xCoordinates;
    //Array of x-coordinates; the first is relative to (0,0), others are relative to previous point
    int16_t *yCoordinates;
    //Array of y-coordinates; the first is relative to (0,0), others are relative to previous point
} simple_glyf_t;


#define ARG_1_AND_2_ARE_WORDS           0b00000000001 //If set, the arguments are words; If not set, they are bytes.
#define ARGS_ARE_XY_VALUES              0b00000000010 //If set, the arguments are xy values; If not set, they are points.

#define ROUND_XY_TO_GRID                0b00000000100 //If set, round the xy values to grid; if not set do not round xy values to grid (relevant only to bit 1 is set)

#define WE_HAVE_A_SCALE                 0b00000001000 //If set, there is a simple scale for the component. If not set, scale is 1.0.

#define COMPONENT_FLAG_ZERO             0b00000010000 //(obsolete; set to zero)
#define MORE_COMPONENTS                 0b00000100000 //If set, at least one additional glyph follows this one.
#define WE_HAVE_AN_X_AND_Y_SCALE        0b00001000000 //If set the x direction will use a different scale than the y direction.

#define WE_HAVE_A_TWO_BY_TWO            0b00010000000 //If set there is a 2-by-2 transformation that will be used to scale the component.

#define WE_HAVE_INSTRUCTIONS            0b00100000000 //If set, instructions for the component character follow the last component.

#define USE_MY_METRICS                  0b01000000000 //Use metrics from this component for the compound glyph.
#define OVERLAP_COMPOUND                0b10000000000 //If set, the components of this compound glyph overlap.

typedef struct compound_glyf_t {
    uint16_t flags; // Component flag;
    uint16_t glyphIndex; // Glyph index of component
    uint16_t argument1; // X-offset for component or point number; type depends on bits 0 and 1 in component flags
    uint16_t argument2; // Y-offset for component or point number type depends on bits 0 and 1 in component flags
    union {
        struct transform1 {
            F2Dot14 scale;
        } transform1;

        struct transform2 {
            F2Dot14 x_scale;
            F2Dot14 y_scale;
        } transform2;

        struct transform3 {
            F2Dot14 x_scale;
            F2Dot14 scale01;
            F2Dot14 scale10;
            F2Dot14 y_scale;
        } transform3;
    };
} compound_glyf_t;


typedef struct glyf_t {
    glyf_table_t glyf_table;
    uFWord aw; // Advance width, in font design units.
    FWord lsb; // Glyph left side bearing, in font design units.
    FWord rsb; // Glyph right side bearing, in font design units.
    uint16_t *endPtsOfContours;
    //Array of last points of each contour; n is the number of contours; array entries are point indices
    point *points; //Array of xy-coordinates; the first is relative to (0,0), others are relative to previous point
} glyf_t;

static inline FWord dim(const glyf_t *g) {
    return (g->glyf_table.xMax - g->glyf_table.xMin) * (g->glyf_table.yMax - g->glyf_table.yMin);
}

static inline uint16_t num_points(glyf_t *const glyf) {
    return glyf->endPtsOfContours[glyf->glyf_table.numberOfContours - 1] + 1;
}

glyf_t *
parse_glyf(table_metadata *glyf_metadata, FILE *ttf_file, uint32_t *loca, uint32_t num_glyf,
           hmtx_t *hmtx, uint16_t num_of_hor_metrics);

void free_glyf(glyf_t *glyf_table, uint32_t num_glyf);

#endif //TEXT_RENDERING_GLYF_H
