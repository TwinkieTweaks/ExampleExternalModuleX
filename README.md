# ExampleExternalModuleX
A template used for making C++ modules for [TwinkieX](https://github.com/TwinkieTweaks/TwinkieX)

## Building
Build the same configuration for both x86 and x64. Each build adds its DLL (`ExampleExternalModuleXX86.dll` or `ExampleExternalModuleXX64.dll`) to `Builds\<Configuration>\ExampleExternalModuleX.txm`.

Put the `.txm` in `Documents\TwinkieX\Modules`, and TwinkieX loads the DLL that matches the game.
