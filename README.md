# Conway's Game of Life (wxWidgets)

This is a C++/Visual Studio implementation of Conway's Game of Life using **wxWidgets**.

## Setup (first time)

This repo uses a **git submodule** for wxWidgets.

```powershell
git submodule update --init --recursive
```

## Build (Visual Studio)

1. Build wxWidgets:
   - Open `wxWidgets-3.2.4/build/msw/wx_vc17.sln`
   - Select `Debug | x64`
   - Build
2. Build the app:
   - Open `GameOfLife.sln`
   - Select `Debug | x64`
   - Build

## Run

Run `x64/Debug/GameOfLife.exe` from Visual Studio or File Explorer.


