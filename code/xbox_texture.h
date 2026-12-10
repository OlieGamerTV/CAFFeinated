#ifndef _XBOXTEX
#define _XBOXTEX

#ifdef _WIN32
#pragma once
#endif

namespace d3d8 {
	enum XboxTexFormat : int {
        D3DFMT_UNKNOWN = -1,
        D3DFMT_A8R8G8B8 = 6,
        D3DFMT_X8R8G8B8 = 7,
        D3DFMT_R5G6B5 = 5,
        D3DFMT_R6G5B5 = 39,
        D3DFMT_X1R5G5B5 = 3,
        D3DFMT_A1R5G5B5 = 2,
        D3DFMT_A4R4G4B4 = 4,
        D3DFMT_A8 = 25,
        D3DFMT_A8B8G8R8 = 58,
        D3DFMT_B8G8R8A8 = 59,
        D3DFMT_R4G4B4A4 = 57,
        D3DFMT_R5G5B5A1 = 56,
        D3DFMT_R8G8B8A8 = 60,
        D3DFMT_R8B8 = 41,
        D3DFMT_G8B8 = 40,
        D3DFMT_P8 = 11,
        D3DFMT_L8 = 0,
        D3DFMT_A8L8 = 26,
        D3DFMT_AL8 = 1,
        D3DFMT_L16 = 50,
        D3DFMT_V8U8 = 40,
        D3DFMT_L6V5U5 = 39,
        D3DFMT_X8L8V8U8 = 7,
        D3DFMT_Q8W8V8U8 = 58,
        D3DFMT_V16U16 = 51,
        D3DFMT_D16_LOCKABLE = 44,
        D3DFMT_D16 = 44,
        D3DFMT_D24S8 = 42,
        D3DFMT_F16 = 45,
        D3DFMT_F24S8 = 43,
        D3DFMT_YUY2 = 36,
        D3DFMT_UYVY = 37,
        D3DFMT_DXT1 = 12,
        D3DFMT_DXT2 = 14,
        D3DFMT_DXT3 = 14,
        D3DFMT_DXT4 = 15,
        D3DFMT_DXT5 = 15,
        D3DFMT_LIN_A1R5G5B5 = 16,
        D3DFMT_LIN_A4R4G4B4 = 29,
        D3DFMT_LIN_A8 = 31,
        D3DFMT_LIN_A8B8G8R8 = 63,
        D3DFMT_LIN_A8R8G8B8 = 18,
        D3DFMT_LIN_B8G8R8A8 = 64,
        D3DFMT_LIN_G8B8 = 23,
        D3DFMT_LIN_R4G4B4A4 = 62,
        D3DFMT_LIN_R5G5B5A1 = 61,
        D3DFMT_LIN_R5G6B5 = 17,
        D3DFMT_LIN_R6G5B5 = 55,
        D3DFMT_LIN_R8B8 = 22,
        D3DFMT_LIN_R8G8B8A8 = 65,
        D3DFMT_LIN_X1R5G5B5 = 28,
        D3DFMT_LIN_X8R8G8B8 = 30,
        D3DFMT_LIN_A8L8 = 32,
        D3DFMT_LIN_AL8 = 27,
        D3DFMT_LIN_L16 = 53,
        D3DFMT_LIN_L8 = 19,
        D3DFMT_LIN_V16U16 = 54,
        D3DFMT_LIN_V8U8 = 23,
        D3DFMT_LIN_L6V5U5 = 55,
        D3DFMT_LIN_X8L8V8U8 = 30,
        D3DFMT_LIN_Q8W8V8U8 = 18,
        D3DFMT_LIN_D24S8 = 46,
        D3DFMT_LIN_F24S8 = 47,
        D3DFMT_LIN_D16 = 48,
        D3DFMT_LIN_F16 = 49,
        D3DFMT_VERTEXDATA = 100,
        D3DFMT_INDEX16 = 101,
        D3DFMT_FORCE_DWORD = 0x7FFFFFFF
	};

	static char* GetTextureFormatName(int format) {
		char* formatName = new char[24];
        
		switch (format) {
		case XboxTexFormat::D3DFMT_L8:
        case XboxTexFormat::D3DFMT_LIN_L8:
			strcpy(formatName, "L8");
			break;
        case XboxTexFormat::D3DFMT_A8:
        case XboxTexFormat::D3DFMT_LIN_A8:
            strcpy(formatName, "A8");
            break;
		case XboxTexFormat::D3DFMT_AL8:
        case XboxTexFormat::D3DFMT_LIN_AL8:
			strcpy(formatName, "AL8");
			break;
        case XboxTexFormat::D3DFMT_A8L8:
        case XboxTexFormat::D3DFMT_LIN_A8L8:
            strcpy(formatName, "A8L8");
            break;
        case XboxTexFormat::D3DFMT_G8B8:
        case XboxTexFormat::D3DFMT_LIN_G8B8:
            strcpy(formatName, "G8B8");
            break;
        case XboxTexFormat::D3DFMT_R8B8:
        case XboxTexFormat::D3DFMT_LIN_R8B8:
            strcpy(formatName, "R8B8");
            break;
		case XboxTexFormat::D3DFMT_DXT1:
			strcpy(formatName, "DXT1");
			break;
		case XboxTexFormat::D3DFMT_DXT3:
			strcpy(formatName, "DXT3");
			break;
		case XboxTexFormat::D3DFMT_DXT5:
			strcpy(formatName, "DXT5");
			break;
        case XboxTexFormat::D3DFMT_B8G8R8A8:
        case XboxTexFormat::D3DFMT_LIN_B8G8R8A8:
            strcpy(formatName, "B8G8R8A8");
            break;
		case XboxTexFormat::D3DFMT_X8L8V8U8:
        case XboxTexFormat::D3DFMT_LIN_X8L8V8U8:
			strcpy(formatName, "X8L8V8U8");
			break;
		case XboxTexFormat::D3DFMT_A8B8G8R8:
		case XboxTexFormat::D3DFMT_LIN_A8R8G8B8:
			strcpy(formatName, "A8B8G8R8");
			break;
		default:
			strcpy(formatName, "UNKNOWN");
			break;
		}

		switch (format) {
		case XboxTexFormat::D3DFMT_LIN_A8R8G8B8:
        case XboxTexFormat::D3DFMT_LIN_B8G8R8A8:
        case XboxTexFormat::D3DFMT_LIN_X8L8V8U8:
		case XboxTexFormat::D3DFMT_LIN_L8:
        case XboxTexFormat::D3DFMT_LIN_AL8:
		case XboxTexFormat::D3DFMT_LIN_R8B8:
		case XboxTexFormat::D3DFMT_LIN_G8B8:
			strcat(formatName, " (Linear)");
			break;
		}

		return formatName;
	}
}

#endif