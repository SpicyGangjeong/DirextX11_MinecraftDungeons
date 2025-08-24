#include "Base64Decoder.h"
void WriteOnTXT(string& strHeight) {
	int iSize[3] = { 17, 4, 25 };
	int X = iSize[0];
	int Y = iSize[1];
	int Z = iSize[2];

	auto vals = DecodeBlocks12_X_Z_Y(strHeight, X, Y, Z);


	LPCWSTR path = TEXT("./Decompressed.txt");
	HANDLE	hFile = CreateFile(path, GENERIC_WRITE, NULL, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	if (hFile == INVALID_HANDLE_VALUE) { 
		return; 
	}
	DWORD	dwByte(0);
	DWORD size = (DWORD)(sizeof(uint16_t) * vals.size());
	WriteFile(hFile, &(vals[0]), size, &dwByte, nullptr);

	CloseHandle(hFile);
}
void WriteBMP_Height(string& strHeight) {
	int iSize[3] = { 17, 4, 25 };
	string height_b64 = "eNqd0VEKACAIRMG3eP87RxBZGhntX4MsYlIPoDWwCyPxPQUiWYAwAQVwh7oidySxw8gHPOyqBPK69c62f4SnAXfaAIo=";
	SaveHeightMapBMP32_ForTerrain(DecodePlane_XZ_BytePerCell(height_b64, iSize[0], iSize[2]), iSize[0], iSize[2], TEXT("MyHeight.bmp"));
}

void ParseBlocks() {
	//string strLoaded = LoadBase64FromFile(TEXT("./Blocks.txt"));
	string strLoaded = "eNqllEuO2zAMhklLu1kI6AkMd1kDyUkCn0EnnH0Xc5VEvoCQWc5CJamnpQSZtkJikZ/oX3wgAaCFzjkFdaF2bt8RMbmI1u3X7XazkVhrfzHYtptjgkpppwRsN4UCrFOZCLDIERVgeWO7aQQ5V00EpaSrBIkqp8SXiBvl1pxHTRUVtmNE1hQR9plMFHSddg06k+tOy7kM1L7Tg5KIqnmRIgHXAspMNTEMDsRxQ6AAkox9ZZM9VfqsFDpdXWmsblzqGT/raQSAVpc50XahtaYD4RchMihrCxCCdq0hFwIH/6LzbclfC8jElmyq6CEAuxcu1nZgtdCTWFclUACRVDx0C9ce6CFEdzF4INKQpvsgNmadNV8aYyy2o7G6mVScw2FQD3cWTYNq0uAzXfsaybHcAdi+H7oHY796fwBD/yzAq5hBBcYpvAQj6Qb3qCElu7UIoJadR1PzQ9sOCuHhoPQwqBiFTQviL+qQB+e1rsdZHlPHcS5/Oyj7cnKPOtqhVf/DXL4xqLGYcVANSX8XltNb8x9YRhbHytKa6DvTtpwfHLQ7PPGfL//tyP9ZJtDHBFoAIUxkwRT8rEzwJ/KXNxOmU/DLooz/GdiAwPu0zMaIP599iODEMrSfRW5awIi/zAsHzNOiTjFyUcDGDyqSQ/jBGrJU2uVEjEwgGucguhzAxidnT8Ys1M8g0lMU9FC/IbxTNh+CpTgx0i0m3X/PeZh0UPLK6UCf3z30BPp3BpF68nG834vcF7/BOUsx1EqprQzK1C8rxVo+Tb7X+N+pyreuFv8kr/vTzAt5f1pLAf1JbW40vug5m08PnO+dfjYh/AFTv4q3";
	WriteOnTXT(strLoaded);
}

int main()
{
	string value = "ds";
	WriteBMP_Height(value);
	ParseBlocks();
	return 0;
}
