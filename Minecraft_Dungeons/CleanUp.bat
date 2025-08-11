
rmdir	.\EngineSDK\Inc\				/s /q
rmdir	.\EngineSDK\Lib\Debug\			/s /q
rmdir	.\EngineSDK\Lib\Release\		/s /q

rmdir	.\Engine\Default\x64\			/s /q
rmdir	.\Client\Default\x64\			/s /q

rmdir	.\Engine\Bin\Debug\				/s /q
rmdir	.\Client\Bin\Debug\				/s /q

rmdir	.\Engine\Bin\Release\			/s /q
rmdir	.\Client\Bin\Release\			/s /q
rmdir	.\.vs\							/s /q


xcopy			/y	.\Engine\ThirdPartyLib\DirectXTK\DirectXTKd.pdb					.\Engine\Default\x64\Debug\
xcopy			/y	.\Engine\ThirdPartyLib\DirectXTK\DirectXTK.pdb					.\Engine\Default\x64\Release\

xcopy			/y	.\Engine\ThirdPartyLib\FX11\Effects11d.pdb					.\Engine\Default\x64\Debug\
xcopy			/y	.\Engine\ThirdPartyLib\FX11\Effects11.pdb					.\Engine\Default\x64\Release\

xcopy			/y	.\Engine\ThirdPartyLib\Assimp\assimp-vc143-mtd.pdb					.\Engine\Default\x64\Debug\
xcopy			/y	.\Engine\ThirdPartyLib\Assimp\assimp-vc143-mt.pdb					.\Engine\Default\x64\Release\