# MCUXpresso SDK : mcuxsdk-middleware-wireless-coex

## Overview

This repo contains coex examples for NXP RT platform.
The repository contains:

- NXP sdk next generation CMake&kconfig files.
- linker script files for coex examples
- configuration files for other middleware (lwip, freertos, mbedtls, etc..)
- coex source files.

## Documentation

Overall details can be reviewed here:[MCUXpresso SDK Online Documentation](https://docs.mcuxpresso.nxp.com/mcuxsdk/latest/introduction/README.html#mcuxpresso-sdk)

## Setup

The following devices/platforms are supported for coex examples.
To learn more about building and running the examples please check:

**SDK Repository (CMake command-line build):**

- RDRW612 -> [README-RW612BGA](build/rdrw612bga/readme.md)

- FRDMRW612 -> [README-FRDMRW612](build/frdmrw612/readme.md)

- EVKCMIMXRT1060 -> [README-EVKCMIMXRT1060](build/evkcmimxrt1060/readme.md)

- EVKBMIMXRT1170 -> [README-EVKBMIMXRT1170](build/evkbmimxrt1170/readme.md)

- FRDM-IMXRT1152 -> [README-FRDM-IMXRT1152](build/frdmimxrt1152/readme.md)

**SDK Package (MCUXpresso IDE build):**

- RDRW612 / FRDMRW612 -> [README-MCUXpresso](third_party/mcuxpresso_support/README.md)

**Note:**
1. Download [MCUXpresso IDE](https://www.nxp.com/products/wireless-connectivity/sub-ghz-ism-bands/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)

2. **(IMPORTANT)** Download [LinkServer](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/linkserver-for-microcontrollers:LINKSERVER). Install **LATEST** LinkServer and the installer offers the possibility to detect and automatically assocaite with existing MCXUpresso IDE products(versions 24.09 or newer). Refer to [GUIDE](https://www.nxp.com/docs/en/user-guide/UG10219.pdf).

## Contribution
Contributions are not currently accepted. Guidelines to contribute will be posted in the future.