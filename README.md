# ExampleExternalModuleX
A template used for making C++ modules for [TwinkieX](https://github.com/TwinkieTweaks/TwinkieX).

This version is made for [TwinkieX v1.0.0 Pre-release 1](https://github.com/TwinkieTweaks/TwinkieX/releases/tag/v1.0.0-pre.1).

## Building
Build the same configuration for both x86 and x64. Each build adds its DLL (`ExampleExternalModuleXX86.dll` or `ExampleExternalModuleXX64.dll`) to `Builds\<Configuration>\ExampleExternalModuleX.txm`.

Put the `.txm` in `Documents\TwinkieX\Modules`, and TwinkieX loads the DLL that matches the game.

## Using the API
Override the `IModule` callbacks you need. They are the same ones a plugin has.

The headers in `sdk/ModuleApi` (all included by `ModuleApi.h`) hold the C++ versions of the plugin API, in the `TwinkieX` namespace.
Dear ImGui, ImPlot and NanoVG are used directly.
Build the module in the same configuration as the TwinkieX it runs with (Release for Release versions of TwinkieX).