// SPDX-License-Identifier: Apache-2.0
#include "m3_sen5x.h"
#include <assert.h>
typedef int16_t (*sen_read_fn)(uint16_t *, uint16_t *, uint16_t *, uint16_t *,
                               int16_t *, int16_t *, int16_t *, int16_t *);
_Static_assert(_Generic(&sen5x_read_measured_values, sen_read_fn: 1, default: 0), "SEN5x API");
int main(void) {
    struct m3_sen_sample s = {123, 4567, -625};
    double x;
    assert(m3_sen5x(true, 0, M3_PM25, &s, &x) && x == 12.3);
    assert(m3_sen5x(true, 0, M3_RH, &s, &x) && x == 45.67);
    assert(m3_sen5x(true, 0, M3_TEMP, &s, &x) && x == -3.125);
    assert(!m3_sen5x(false, 0, M3_TEMP, &s, &x) && isnan(x));
    assert(!m3_sen5x(true, -1, M3_TEMP, &s, &x));
    s = (struct m3_sen_sample){UINT16_MAX, INT16_MAX, INT16_MAX};
    assert(!m3_sen5x(true, 0, M3_PM25, &s, &x));
    assert(!m3_sen5x(true, 0, M3_RH, &s, &x));
    assert(!m3_sen5x(true, 0, M3_TEMP, &s, &x));
}
