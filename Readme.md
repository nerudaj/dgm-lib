[![Windows-MSVC-CI](https://github.com/nerudaj/dgm-lib/actions/workflows/main.yml/badge.svg)](https://github.com/nerudaj/dgm-lib/actions/workflows/main.yml) 
[![Windows-Clang-Ninja-CI](https://github.com/nerudaj/dgm-lib/actions/workflows/main-clang.yml/badge.svg)](https://github.com/nerudaj/dgm-lib/actions/workflows/main-clang.yml) 
[![CI-Ubuntu-Ninja-Clang](https://github.com/nerudaj/dgm-lib/actions/workflows/main-clang-ubuntu.yml/badge.svg)](https://github.com/nerudaj/dgm-lib/actions/workflows/main-clang-ubuntu.yml)
[![Android-CI](https://github.com/nerudaj/dgm-lib/actions/workflows/android.yml/badge.svg?branch=main)](https://github.com/nerudaj/dgm-lib/actions/workflows/android.yml) 
[![IntegrationTests](https://github.com/nerudaj/dgm-lib/actions/workflows/integration.yml/badge.svg)](https://github.com/nerudaj/dgm-lib/actions/workflows/integration.yml) 

# dgm-lib

This project is an extension library for [SFML](http://sfml-dev.org). The library provides primitives for collision computations, vector manipulations, animations, particle system and convenience wrappers for main render window and camera manipulation. The library is fully compatible with Visual Studio 2022 and Clang for Android (shipped with Android Studio).

Hello world (opens a window and shows a red circle within):

```cpp
#include <DGM/dgm.hpp>

int main(int, char* [])
{
	auto&& window = dgm::Window({ 1280,720 }, "Test", false);

	const dgm::Circle circle({640.f, 360.f}, 20.f);

	while (window.isOpen())
	{
		while (const auto event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>()) std::ignore = window.close();
		}

		window.clear();

		circle.debugRender(window, sf::Color::Red);

		window.display();
	}

	return 0;
}
```

## Contributing

AI-generated contributions are prohibited. For other kinds of contributions, please check out [CONTRIBUTING.md](CONTRIBUTING.md).

## Table of contents

 * [Requirements](#requirements)
 * [How to build](#how-to-build)
 * [Integration](#integration)
 * [Development](#development)
 * [Examples](#examples)
 * [Documentation](#documentation)
 * [Dependencies](#dependencies)
 * [Versioning](#versioning)
 * [Who's using dgm-lib?](#whos-using-dgm-lib)

## Requirements

* CMake v3.31 or newer
* Microsoft Visual Studio 2022
* OR Clang 18 or newer + Ninja

## How to build:

### Windows + MSVC:

```
cmake --preset msvc-2022
cmake --build --preset msvc-2022[-release]
ctest --preset msvc-2022[-release]
```

Or you can just open the folder in Visual Studio if you have the CMake tools installed.

### Windows + Clang

You can use these `winget` commands to install the necessary dependencies:

```
winget install kitware.cmake
winget install MartinStorsjo.LLVM-MinGW.UCRT
winget install Ninja-build.Ninja
```

Now the build will work:

```
cmake --preset clang
cmake --build --preset clang[-release]
ctest --preset clang[-release]
```

### Ubuntu-based systems

You need Clang 18 or newer installed. If `clang++ --version` outputs the correct version, you are fine. If you are on an older distro
and installed newer clang via `llvm.sh`, it is available under `clang++-<version>`, so you need to set an environment variable `CLANG_SUFFIX` to `-<version>`. There are also additional system dependencies you need to install through `install_ubuntu_deps.sh` script. It requires your clang version (18, 19, 20, ...) as its only argument:

```sh
sudo bash install_ubuntu_deps.sh 18 # If you have clang v18
cmake --preset clang
cmake --build --preset clang[-release]
ctest --preset clang[-release]
```

## Integration

### Integration using CMake

`FetchContent` can be used to download `dgm-lib` from GitHub and integrated. Alternatively, you can fetch prebuild release binaries and link them through `find_package`. See [integration guide](docs/integration.md) on how to do so.

### Integration from releases

Under Releases section on Github you can find prepared releases.

## Development

Dependencies are managed via CPM (unless disabled).

Project has following options:

 * `DGM_BUILD_TESTS` - Default: ON. When enabled, unit-tests target is created.
 * `DGM_BUILD_EXAMPLES` - Default: ON. When enabled, example targets are created.
 * `DGM_BUILD_SANDBOX` - Default: ON. When enabled, simple sandbox target with window is created so developer can play around with features.
 * `DGM_ENABLE_LINTER` - Default: OFF. MSVC only. When enabled, clang-tidy is enabled for MSVC builds. It is off by default because it doubles build times.
 * `DGM_BOOTSTRAP_CPM` - Default: ON. When enable, newest version of CMake Package Manager is downloaded and included. This is required for dependencies. Only turn OFF when your project is also using CPM.
 * `DGM_OVERRIDE_RUNTIME_OUTPUT_DIR` - Default: ON. When enabled, all runtime build artifacts (dlls and exes), even those from depedencies are compiled into one common folder (`${CMAKE_BINARY_DIR}/Compiled`). This way executables can be run right away without worrying about DLL lookup.
 * `DGM_DONT_LOOK_FOR_SFML` - Default: OFF. When enabled, CMake won't attempt to locate SFML through `find_package`.
 * `DGM_DONT_FETCH_SFML` - Default: OFF. When enabled, CMake won't bring in SFML through CPM.
 * `DGM_DONT_LOOK_FOR_JSON` - Default: OFF. When enabled, CMake won't attempt to locate nlohmann::json through `find_package`.
 * `DGM_DONT_FETCH_JSON` - Default: OFF. WHen enabled, CMake won't bring in nlohmann::json through CPM.

`DGM_BUILD_*` and `DGM_OVERRIDE_RUNTIME_OUTPUT_DIR` options are disabled when the library is used as a dependency to improve build times and to ensure proper placement of build artifacts. The `DGM_DONT_LOOK_FOR_SFML` and `DGM_DONT_FETCH_SFML` are used to affect how SFML is sourced into the library. If you for example use both TGUI and dgm-lib, you want to ensure both these libraries are using the same version of SFML. Therefore, you can disable automatic fetching. On the other hand, if you only want to use SFML from within dgm-lib, you can save time during configure by not looking for SFML and fetching it through CPM right away. Same applies for `DGM_DONT_LOOK_FOR_JSON`/`DGM_DONT_FETCH_JSON`.

## Examples

Check out the [examples](examples) folder for demos of various features of this library, namely:
 - [Tilemaps](examples/example-01-tilemap/Main.cpp)
 - [Controller integration](examples/example-02-controller/Main.cpp)
 - [Math utilities](examples/example-03-math/Main.cpp)
 - [Particle effects](examples/example-04-particle-effects/Main.cpp)
 - [Camera](examples/example-05-camera-manual-control/Main.cpp)
 - [Multiple cameras](examples/example-10-camera-minimap/Main.cpp)
 - [Spatial buffer](examples/example-06-spatial-buffer/Main.cpp)
 - [Texture atlas](examples/example-07-texture-atlas/Main.cpp)
 - [Pathfinding](examples/example-08-pathfind/Main.cpp)
 - [Collisions](examples/example-09-collisions/Main.cpp)
 - [App state pattern](examples/example-11-appstate/Main.cpp)
 - [Raycasting](examples/example-12-raycaster/Main.cpp)
 - [Android compilation](examples/example-android)

## Documentation

 * [App State Pattern](docs/app.md)
 * [Texture Atlas](docs/texture_atlas.md)

## Dependencies

This project depends on couple other projects:

* sfml
* nlohmann/json
* catch2 (unit-tests target)

These are fetched automatically through CMake CPM.

## Versioning

This library is trying its best to follow the semantic versioning.

### Breaking changes

 * Minor breaking changes such as adding `final` or `[[nodiscard]]` are allowed to happen without prior notice
 * Moderate breaking changes (removing a method from interface, dropping CMake option) can happen only after deprecation in the previous minor version
 * Major breaking change (migration to a next major version of SFML) would only happen with a next major version bump

## Who's using dgm-lib?

 * [Rend](https://nerudaj.itch.io/Rend) - Retro arena FPS
 * [MagRider](https://nerudaj.itch.io/MagRider) - Magnetic platformer
 * [Mansion Malevolence](https://nerudaj.itch.io/MansionMalevolence) - Resident Evil demaked into a solitaire card game
