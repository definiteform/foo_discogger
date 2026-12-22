# Building this fork

64-bit release build, with Visual Studio 2026 Build Tools (toolset v145).

## What you need

| | Version used | Where it goes |
|---|---|---|
| [foobar2000 SDK](https://www.foobar2000.org/SDK) | 2025-03-07 | `sdk` |
| this repository | | `sdk/foobar2000/foo_discogger` |
| [WTL](https://sourceforge.net/projects/wtl/) | 10_9163 | anywhere; add its `Include` folder to the include path |
| [Jansson](https://github.com/akheron/jansson) | 2.14 | static library `foo_discogger/x64/Release/jansson.lib` |
| [liboauthcpp](https://github.com/sirikata/liboauthcpp) | master | static library `foo_discogger/x64/Release/oauthcpp.lib` |
| [SQLite amalgamation](https://www.sqlite.org/download.html) | 3.55.0 | static library `sdk/foobar2000/disgogger libs/sqlite-amal-336/x64/Release/sqlite3.lib` (spelled as in the project file) |
| [zlib](https://www.zlib.net/) | 1.3.1 | static library, passed to the linker |

Build the libraries with `/O2 /MD /DNDEBUG`. Compile SQLite with `/FI sqlite3ren.h` (in this repository) and `/DSQLITE_THREADSAFE=1`.

## Build

From an x64 developer command prompt, in `sdk`:

```
set CL=/I"<WTL>\Include" /DSEARCH_AT
msbuild libPPUI\libPPUI.vcxproj /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145
set LINK="<path>\libPPUI.lib" "<path>\zlib.lib" /PDBALTPATH:foo_discogger.pdb
msbuild foobar2000\foo_discogger\foo_discogger.vcxproj /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145 /p:SolutionDir=<full path>\foobar2000\foo_discogger\
```

`CONSUMER_KEY` and `CONSUMER_SECRET` in `fetcher.h` are placeholders. Without real Discogs app keys, sign in with a personal access token.

## Package

A `.fb2k-component` is a zip file. Put `foo_discogger.dll`, `foo_discogger.dll.db`, `foo_discogs_help.html` and `titleformat_help.css` in a folder named `x64` inside it.
