# RSA-CPP

This is a simple implementation of the RSA cryptosystem using C++ and the GMP library for big integers. I developed this script as part of a 3-month school project and presentation to explain how RSA works and its historical development.

## Build

### Nix (recommended for MacOS and Linux)

> [!NOTE]
>
> I'm using NixOS as my day-to-day OS, and I have found that **Nix** with **Flakes** was the
> simplest and fastest way for me to setup C/C++ project with external libraries.

To build this project, first make sure you have [Nix](https://nixos.org/download/) installed as a
package manager and [direnv](https://direnv.net/) as a shell extension.

Then, configure it to enable [Flakes](https://nixos.wiki/wiki/flakes) according to your setup.

Once you're ready, you can start by cloning this repo

```bash
git clone https://github.com/leoraclet/rsa-cpp
cd rsa-cpp
```

> [!TIP]
>
> Now, **direnv** should load the environment when inside the project directory, if not, try
>
> ```bash
> direnv allow
> ```

The `flake.nix` file is where the project's environment is defined, and you can see in it that
[CMake](https://cmake.org/) is part of the packages. So, if everything went well, you should be able
to build the project like so

```bash
cmake -B build -S .
cd build
cmake --build .
```

Then, you can run the produced executable in `build` with

```bash
cd build/   # Move to build directory
./rsa_cpp   # Run executable
```

> [!IMPORTANT]
> You can complete all the steps above by simply running `make` using the provided Makefile.

### Windows (WSL)

> [!WARNING]
>
> I have **NOT** tested the building process on Windows, so you're basically on your own for this.

The best solution to build this project on Windows is to use
[WSL](https://learn.microsoft.com/en-us/windows/wsl/install) and follow the
[Nix](#nix-recommended-for-macos-and-linux) way in it.

You can start by installing nix [over here](https://nixos.org/download/#nix-install-windows).
