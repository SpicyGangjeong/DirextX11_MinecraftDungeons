#include "Base64Decoder.h"
int iSize[3] = { 38, 13, 42 };
void WriteOnTXT(string& strHeight) {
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
	DWORD size = (DWORD)(sizeof(uint8_t) * vals.size());
	WriteFile(hFile, &(vals[0]), size, &dwByte, nullptr);

	CloseHandle(hFile);
}
void WriteBMP_Height(string& strHeight) {
	string height_b64 = "eNrd0t0KgCAMBeDNqRe693/eppKkprvKqAP9QB9iZwJsCMpF/1aUBIWgLwXgtigs0ZTJj3yf7x4v791auF2Z+g1XShiWP1wqg2dKBy6lbWLsRUBOo9yoxiZfUfUcLJV0YXRFRKQrK9FVqlpXXgI2z8XOFJd5OM/MPkm+UyFykzg58f1o4XH1yRxjfAVc";
	SaveHeightMapBMP32_ForTerrain(DecodePlane_XZ_BytePerCell(height_b64, iSize[0], iSize[2]), iSize[0], iSize[2], TEXT("MyHeight.bmp"));
}

void ParseBlocks() {
	//string strLoaded = LoadBase64FromFile(TEXT("./Blocks.txt"));
	string strLoaded = "eNrtWj1v2zAUfEKlAp0iosgsIGsNuEWQpVN/QgPUczrl93S3ES6Z/OvkAJ1VUh8UTVLSs0O5pPUuiRCfj9QTxeNZsgAugTRNr1zFOWOMZ3xCldW4iIo3mFI172eiejatcvX1QeHSqgSjSsb74j1YPQYOVWajbQLjMsd48kBVuOpPU700mFKtJKZUqy8SqwFVVwxL0yxN2VBf6lT3L4AQNnj7d8UqxurN1Hpfbx8uotKXtxEVa8qvN8Mq7X+jL/4e1Qs7R7Xv/tuP7XG/h1q4H1Xp2VGPwXr9fb0+Hgl+vP+6FyZ+jlce/mCrHCOJUrEXfyqxx1eBaZVccYdH/WQVoi5/KtbUxbar1XYrXjjncn3KJIRqteXWGSQECtxZilaFy44A60dlx2x1nQOO4rWEGVNpq0ebHWIzmR2iFw5mdqAqxVEnHLWnPQrKSJiB7o3sGFYh9uhPpbJjt5PZ4Z7L6lPCVrwQ2QGUHXEgpPVyBlW02aEfQxzZMWtdC84OXPfnJcylsqMBTGWHBGUHISRQdpyo8gk/2eEYCcqOk1VmwgymAi5h9FQYv+6QmMyO7nYuZQchGLCpy/lG5XEl96qKu3ovqnaNOhqJjNm9NI8hTKns/nmgKlz1nlVGwgyomoR57cRuVQcZHfYZbFVdaKjHHSZvvxEIFwJu9YVAVXFX70fFHCNhr4Xdgz0THRPlgzKvYVyq5gE5BjuRHTvJOLPDAXAB8Z2OZxVh8Yh79Y27esqOBVPN3SyxEdlRM0PZYSYIuJChJhNSRdlBwCDu1Tfu6ik7FkxRdhAiR9yrb9zVU3YsmKLsIESOuFffuKun7FgwpR7DmsoO+r6DQCAQCC1UuqvscMpQyUEgEAiEZQCZHZgbVoRrQsWKwqAOjJ1BVVVlUof6Wncu6qdFZYaqqpqieko9ql6IdxoqUZSxLz9U8h7q8/29SX0F+KZRsk2egK66qepjUwcYKqoIwKpDbrM/vFCH+vfs7h+HKTkDyuOGIF6Du4gcoC0iUbvL81ac2RU4qFsUlb3drU3q7+bJOBo3Zfb1EUUloq/8GYqbfpQPcuo9/4Y8ivkXNtzuKL1Qg+7A9YVD11AzjFlEXpWmO8qyhL6d0cpB4Up39dUZpsdN544jymqIomp3/IJCG+WyXphLKMkd78ac7mhwIXeMUP/VHbZ+zDDnuON2s7HcIUDu8IKrd0ehigjDHQ6qM8yRFZ4c1GYjaCM7AMgds8Exff94pGbuHkGJxdV0xx91WfjJbhUG1RlGo4QV3u7udCoRx8ZAbPtRjuu6N3iEmh3eqMKRHWry4LIjDMpOGOGLxxISfZQBNpY7yo0VWC4KHLG2dJA7jFYRUUlRHSo5qXV3VLY77I9zLorcYYPcYbSKiCJ3zA1yh9EqIorcMTfIHUariCh53WG5w74qd8x7HEUgxIuD3MhJXfQc3bIiECRc7ii1560Cxj+t9h2p";
	WriteOnTXT(strLoaded);
}

int main()
{
	string value = "ds";
	WriteBMP_Height(value);
	ParseBlocks();
	return 0;
}
