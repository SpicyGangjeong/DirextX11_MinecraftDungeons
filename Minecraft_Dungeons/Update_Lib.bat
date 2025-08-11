
xcopy			/y/s	.\Engine\Public\*.*					.\EngineSDK\Inc\

xcopy			/y		.\Engine\Bin\Debug\Engine.dll				.\Client\Bin\Debug\
xcopy			/y		.\Engine\Bin\Release\Engine.dll				.\Client\Bin\Release\

xcopy			/y		.\Engine\Bin\fMod\fMod.dll					.\Client\Bin\Debug\
xcopy			/y		.\Engine\Bin\fMod\fMod.dll					.\Client\Bin\Release\

xcopy			/y		.\Engine\Bin\Assimp\assimp-vc143-mtd.dll	.\Client\Bin\Debug\
xcopy			/y		.\Engine\Bin\Assimp\assimp-vc143-mt.dll		.\Client\Bin\Release\

xcopy			/y		.\Engine\Bin\Debug\Engine.lib				.\EngineSDK\Lib\Debug\
xcopy			/y		.\Engine\Bin\Release\Engine.lib				.\EngineSDK\Lib\Release\