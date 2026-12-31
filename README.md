# Flycast for the PS4 and PS5

A port of [Flycast](https://github.com/flyinghead/flycast), the Sega Dreamcast,
Naomi and Atomiswave emulator, to the PS4 and PS5.

## Download
Prebuilt pkgs are on the [releases](../../releases)
page, and every CI build has one as an artifact.

## Building
With the LibreSCE SDK and its libraries installed, which are in the
[releases of pacbrew](https://github.com/libre-sce-dev/pacbrew/releases):
```sh
export LIBRE_SCE_SDK=/opt/libre-sce-sdk
./build.sh ps4
./build.sh ps5
```
This fetches Flycast, and makes `flycast-ps4.pkg` or `flycast-ps5.pkg`. Set
`FLYCAST_VER` to build another Flycast revision.

Flycast is built with two small patches, which make the emulation of the CPU faster.
What else the consoles need is in `sce.cmake`, which is added to its `CMakeLists.txt`,
`sce_main.cpp`, which starts it, and `sce_vmem.cpp`, for the address space of the
Dreamcast.

DreamLink, for Dreamcast accessories on USB, is built, but does not work yet: SDL
only shows the controllers of the consoles, and Flycast looks for others there.

## Usage
- Put your games on USB.
- Settings are kept in `/download0/.config/flycast`, saves and states in
  `/download0/.data/flycast`.
- Only Vulkan is supported, not OpenGL.
- On a PS4 Pro, Flycast runs in Pro mode.
- Flycast's log is in the kernel log (klog).

## License
The patches and scripts here are under the same license as Flycast, the
GNU General Public License version 2 or (at your option) any later version,
see [LICENSE](LICENSE).
