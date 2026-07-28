# micradar_r60_uart_protocol

ESP-IDF component with protocol definitions, frame validation, and message builders/parsers for MicRadar R60 60GHz UART radar modules.

## Features

- Frame parsing with header/trailer validation
- Checksum calculation and verification
- Typed message helpers for sleep/fall/presence/breath/heart profiles
- OTA command helpers

## ESP-IDF Compatibility

- ESP-IDF >= 5.2

## Install in another project

Add this dependency to your project `idf_component.yml`:

```yaml
dependencies:
  mindelllo/micradar_r60_uart_protocol: "^1.0.0"
```

Then include in code:

```cpp
#include "radar_60g_message.h"
```

## Build-time profile flags

This library preserves the original profile-gated classes:

- `CONFIG_RADAR_SENSOR_PROFILE_FALL`
- `CONFIG_RADAR_SENSOR_PROFILE_SLEEP`

If these options are disabled in your project `sdkconfig`, related classes are not compiled.

## Local development

```bash
idf.py reconfigure
idf.py build
```

## Publishing to ESP Component Registry

### One-time login

```bash
compote registry login --profile "default" --registry-url "https://components.espressif.com" --default-namespace mindelllo
```

### Upload current version from repository root

```bash
compote component upload --name micradar_r60_uart_protocol
```

## License

MIT
