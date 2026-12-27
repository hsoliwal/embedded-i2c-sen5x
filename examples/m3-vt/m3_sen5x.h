// SPDX-License-Identifier: Apache-2.0
#ifndef M3_SEN5X_H
#define M3_SEN5X_H
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "sen5x_i2c.h"

enum m3_sen_metric { M3_PM25, M3_RH, M3_TEMP };
struct m3_sen_sample { uint16_t pm2p5; int16_t humidity; int16_t temperature; };

/** Convert one authorized channel of a completed SEN54/55 measured-values call. */
static inline bool m3_sen5x(bool approved, int16_t status, enum m3_sen_metric metric,
                            const struct m3_sen_sample *sample, double *out)
{
    if (!out) return false;
    *out = NAN;
    if (!approved || status != 0 || !sample) return false;
    switch (metric) {
    case M3_PM25:
        if (sample->pm2p5 != UINT16_MAX) *out = sample->pm2p5 / 10.0;
        break;
    case M3_RH:
        if (sample->humidity >= 0 && sample->humidity <= 10000) *out = sample->humidity / 100.0;
        break;
    case M3_TEMP:
        if (sample->temperature >= -20000 && sample->temperature <= 30000)
            *out = sample->temperature / 200.0;
        break;
    }
    return isfinite(*out);
}
#endif
