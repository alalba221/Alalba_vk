Built on Vulkan-based graphics platform, it is being developed for my personal hobby and planned to be used for my graphics and parallel computing course projects. This semester, it is being used to complete assignments and experiments for the course DPA8190, and it is still being improved

![image-20231103173600179](demo/shadowmap.png)

## Build

Requirements: Clang, CMake 3.24+, Ninja, the [Vulkan SDK](https://vulkan.lunarg.com/sdk/home) 1.3+, and a discrete GPU with ray tracing support. The Ninja that comes with Visual Studio 2022 Community is found automatically. On Windows, Clang also needs the "Desktop development with C++" workload of Visual Studio or its Build Tools.

The third-party libraries are git submodules. Clone with `--recursive`, or in an existing clone run:

```sh
git submodule update --init
```

On Debian/Ubuntu, GLFW also needs:

```sh
sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

Build, then run each app from its own folder, because models and shaders are loaded relative to it:

```sh
cmake --preset debug          # or release
cmake --build --preset debug
cmake --build --preset debug --target shaders   # only after editing shaders
cd Sandbox
../build/debug/bin/Sandbox
```

In VS Code, `Ctrl+Shift+B` builds and `F5` runs the Sandbox configuration selected in the Run and Debug panel.
