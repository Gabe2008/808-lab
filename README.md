# 808 Lab

A free distorted-808 effect for FL Studio and other music programs (Windows 64-bit, VST3). One plugin holds the kinds of effects people chain on their 808s, and it can load FL Studio effect presets.

![808 Lab](screenshot.png)

## Install

1. Download `808.Lab.Plugin.zip` from the [latest release](../../releases/latest).
2. Close your music program.
3. Copy the whole `808 Lab.vst3` folder into `C:\Program Files\Common Files\VST3`.
4. In FL Studio: Options > Manage plugins > Find installed plugins, then add "808 Lab" to the 808's mixer track.

## What it does

- 149 built-in presets in five libraries: lilskam, xool, 1stopjuggin, 1740 and pretax
- Imports `.fst` presets, `.flp` projects and its own `.808` files, by button or drag and drop
- Screens show the sound live: spectrum in EQs and filters, wave and working point in distortion curves
- 808goodizer (louder on small speakers), 808clearizer (rounder and fuller), 808sharpener (clearer top)
- "supported plugins" lists every effect it can read, and which ones were never checked against the real thing. Presets using those get a warning sign.

More detail is in [READ ME.txt](READ%20ME.txt).

## Credits

The built-in presets are converted copies of kit presets made by @lilskamx, the krash & xool kit makers, @1stopjuggin, the makers of the 1740 (Perc40 Inspired) kit and @prodpretax. They belong to their makers.

Every effect is its own remake. None of the original plugins or their code are included, and their makers did not make or approve this. Effects have plain names. Real plugin names are only used to say which presets 808 Lab can read, and they belong to their owners.

## Build

`src/plugin.cpp` includes everything else and `src/factory.cpp` holds the built-in presets. You need the [VST3 SDK](https://github.com/steinbergmedia/vst3sdk) and a C++20 compiler for Windows. It was built with zig:

```
zig c++ -target x86_64-windows-gnu -std=c++20 -O2 -DRELEASE=1 -DNDEBUG -I<vst3sdk> -c src/plugin.cpp
zig c++ -target x86_64-windows-gnu -shared -s -O2 *.o src/factory.cpp -o "808 Lab.vst3" -lgdi32 -luser32 -lgdiplus -lcomdlg32 -lshell32 -lshlwapi -lole32 -luuid
```

The second line also needs these SDK files compiled to `.o`: from `base`, `baseiids fbuffer fdebug flock fobject fstreamer fstring updatehandler`; from `pluginterfaces/base`, `conststringtable coreiids funknown ustring`; from `public.sdk/source`, `dllmain moduleinit pluginfactory pluginview commoniids vstbus vstcomponentbase vstinitiids vstparameters vstsinglecomponenteffect`.

Third-party licences are in [Licenses.txt](Licenses.txt).
