# Stulu Engine [![License](https://img.shields.io/github/license/Stulu08/Sengine.svg)](https://github.com/Stulu08/SEngine/blob/master/LICENSE)

<p align="center">
  <picture>
     <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/stulu08/SEngine/main/Resources/Logo/PNG - Logo - White.png">
     <img width="600" height="600" src="https://raw.githubusercontent.com/stulu08/SEngine/main/Resources/Logo/PNG - Logo - Black.png">
  </picture>
</p>

The Stulu Engine is an 3D and 2D Game Engine which is write with the tutorial series by The Cherno on Youtube. It runs currently only on windows with opengl and not very much is implemented.

***
## Install the Engine with Stulu Hub

- Download the [Stulu Hub Setup](https://engine.stulu.de/download/hub/Stulu%20Hub%20Setup.exe)

- Install it using the setup

- Open it and navigate to Engine

- Click Install

- Select your Version and Platform and click Install Engine

***
## Install the Engine without Stulu Hub

- Select your version [here](https://engine.stulu.de/download/)

- Download the Engine

- Extract the zip File

- Note: [this](https://engine.stulu.de/download/default/) Folder is an Project template

***
## Create a Project

- Go to Projects tab in Stulu Hub

- Click Create Project

- Select a Folder

- Double Click the project to open it

***
## Project Structure

- `Assets` contains scenes, models, C# scripts and optionally C++ code

- `Config/Project.ini` contains name, publisher and start scene, they can be changed in the editor under Settings > Project

- `Runtime` contains the entry point of the game, window, application settings and start up can be changed there in code

- `premake5.lua` only includes the build rules of the installed engine, see [ADR 001](docs/adr/001-build-rules-belong-to-the-sdk.md)

- The editor compiles scripts and C++ code when it opens the project, this requires Visual Studio 2022 or newer with the C++ and .NET desktop workloads

- C++ code has to export one module with `ST_EXPORT_MODULE`, see [ADR 002](docs/adr/002-native-assemblies-export-a-module.md)

***
## Build a Game

- Select a start scene in Settings > Project

- Click File > Build Game, or build and start the `Runtime` project of the generated `Assembly` solution in Visual Studio, it has to use the same configuration as the editor

- The finished game is in the `Build` folder of the project

- Other computers need the [Visual C++ Redistributable](https://aka.ms/vc14/vc_redist.x64.exe) to run it, games built with the Debug configuration only run on computers with Visual Studio

***
## Build the Engine

- Clone the repository with all the submodules

- Run the [setup.bat](https://github.com/stulu08/SEngine/blob/main/scripts/setup.bat) file to install or check for python, vulkan and mono and to generate the solution for Visual Studio 2022 or 2026

- Open the Solution and build the `Editor` project

- The finished engine is in `Engine/Build/<Configuration>-windows-x86_64/Editor`


***
### Next
- Vulkan
- Much optimization(my code is garbage)
- More Physics(Joints, Springs, 2D)
- Shadows
- File Watcher


Icons for the Assets Explorer made by [Freepik](https://www.freepik.com) from [www.flaticon.com](https://www.flaticon.com/)

Created with the tutorial series by [The Cherno](https://www.youtube.com/playlist?list=PLlrATfBNZ98dC-V-N3m0Go4deliWHPFwT) ([License](https://github.com/TheCherno/Hazel/blob/master/LICENSE))
#### Copyright © 2022 Julian Bents
