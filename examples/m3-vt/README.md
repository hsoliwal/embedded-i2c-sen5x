<!-- SPDX-License-Identifier: Apache-2.0 -->
# SEN54 and SEN55 measured values

Include `m3_sen5x.h` in a C11 host. For the same completed `sen5x_read_measured_values` call, pass its status and bind output arguments 2, 5 and 6 to `pm2p5`, `humidity` and `temperature`. The adapter converts the authorized field only. PM2.5 divides by 10 for µg/m³, humidity by 100 for %RH and temperature by 200 for °C. Missing sentinels and values outside the example schema are withheld. Require fresh data and model-specific calibration before use.

The caller must supply current scope and purpose authorization. This optional example starts no collection and provides no publication authority.

## Offline check

Run `sh examples/m3-vt/check.sh` from a [pinned source checkout](https://github.com/Sensirion/embedded-i2c-sen5x/tree/890335056283b0efb51c921fc06a0c1626a19953) containing this example. Alternatively, pass the SDK checkout path as the first argument to `check.sh`. Requires a host compiler, `sha256sum` and original source line endings.

The check verifies the eight-pointer function signature and exercises sentinel rejection and unit conversion. It does not issue I²C commands.
