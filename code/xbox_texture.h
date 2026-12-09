#ifndef _XBOXTEX
#define _XBOXTEX

#ifdef _WIN32
#pragma once
#endif

enum XboxTexFormat : int {
	DXT1 = 0xC,
	DXT3 = 0xE,
	DXT5 = 0xF,
	B8G8R8A8 = 0x12,
	LIN_R4G4B4A4 = 0x1A,
	LIN_R8G8B8A8 = 0x3A
};

static char* GetXboxTextureFormatName(int format) {
	char* formatName = new char[12];

	switch (format) {
	case XboxTexFormat::DXT1:
		strcpy(formatName, "DXT1");
		break;
	case XboxTexFormat::DXT3:
		strcpy(formatName, "DXT3");
		break;
	case XboxTexFormat::DXT5:
		strcpy(formatName, "DXT5");
		break;
	case XboxTexFormat::B8G8R8A8:
		strcpy(formatName, "B8G8R8A8");
		break;
	case XboxTexFormat::LIN_R4G4B4A4:
		strcpy(formatName, "R4G4B4A4 (Linear)");
		break;
	case XboxTexFormat::LIN_R8G8B8A8:
		strcpy(formatName, "R8G8B8A8 (Linear)");
		break;
	default:
		strcpy(formatName, "UNKNOWN");
		break;
	}

	return formatName;
}

#endif