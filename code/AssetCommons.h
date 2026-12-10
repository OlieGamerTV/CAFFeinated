#pragma once
#include "CommonReader.h"

// Enables verbosity on the hashing code.
const bool VERBOSE_PRINTOUT = false;

/// <summary>
/// A large array of bytes (1024 entries) that are used for generating the aid hash for Nuts & Bolts and Kinect Sports.
/// </summary>
static const uint32_t typed_HashArray[] = {
	0x00,0x00,0x00,0x00,
0x77,0x07,0x30,0x96,
0xee,0x0e,0x61,0x2c,
0x99,0x09,0x51,0xba,
0x07,0x6d,0xc4,0x19,
0x70,0x6a,0xf4,0x8f,
0xe9,0x63,0xa5,0x35,
0x9e,0x64,0x95,0xa3,
0x0e,0xdb,0x88,0x32,
0x79,0xdc,0xb8,0xa4,
0xe0,0xd5,0xe9,0x1e,
0x97,0xd2,0xd9,0x88,
0x09,0xb6,0x4c,0x2b,
0x7e,0xb1,0x7c,0xbd,
0xe7,0xb8,0x2d,0x07,
0x90,0xbf,0x1d,0x91,
0x1d,0xb7,0x10,0x64,
0x6a,0xb0,0x20,0xf2,
0xf3,0xb9,0x71,0x48,
0x84,0xbe,0x41,0xde,
0x1a,0xda,0xd4,0x7d,
0x6d,0xdd,0xe4,0xeb,
0xf4,0xd4,0xb5,0x51,
0x83,0xd3,0x85,0xc7,
0x13,0x6c,0x98,0x56,
0x64,0x6b,0xa8,0xc0,
0xfd,0x62,0xf9,0x7a,
0x8a,0x65,0xc9,0xec,
0x14,
0x01,
0x5c,
0x4f,
0x63,
0x06,
0x6c,
0xd9,
0xfa,
0x0f,
0x3d,
0x63,
0x8d,
0x08,
0x0d,
0xf5,
0x3b,
0x6e,
0x20,
0xc8,
0x4c,
0x69,
0x10,
0x5e,
0xd5,
0x60,
0x41,
0xe4,
0xa2,
0x67,
0x71,
0x72,
0x3c,
0x03,
0xe4,
0xd1,
0x4b,
0x04,
0xd4,
0x47,
0xd2,
0x0d,
0x85,
0xfd,
0xa5,
0x0a,
0xb5,
0x6b,
0x35,
0xb5,
0xa8,
0xfa,
0x42,
0xb2,
0x98,
0x6c,
0xdb,
0xbb,
0xc9,
0xd6,
0xac,
0xbc,
0xf9,
0x40,
0x32,
0xd8,
0x6c,
0xe3,
0x45,
0xdf,
0x5c,
0x75,
0xdc,
0xd6,
0x0d,
0xcf,
0xab,
0xd1,
0x3d,
0x59,
0x26,
0xd9,
0x30,
0xac,
0x51,
0xde,
0x00,
0x3a,
0xc8,
0xd7,
0x51,
0x80,
0xbf,
0xd0,
0x61,
0x16,
0x21,
0xb4,
0xf4,
0xb5,
0x56,
0xb3,
0xc4,
0x23,
0xcf,
0xba,
0x95,
0x99,
0xb8,
0xbd,
0xa5,
0x0f,
0x28,
0x02,
0xb8,
0x9e,
0x5f,
0x05,
0x88,
0x08,
0xc6,
0x0c,
0xd9,
0xb2,
0xb1,
0x0b,
0xe9,
0x24,
0x2f,
0x6f,
0x7c,
0x87,
0x58,
0x68,
0x4c,
0x11,
0xc1,
0x61,
0x1d,
0xab,
0xb6,
0x66,
0x2d,
0x3d,
0x76,
0xdc,
0x41,
0x90,
0x01,
0xdb,
0x71,
0x06,
0x98,
0xd2,
0x20,
0xbc,
0xef,
0xd5,
0x10,
0x2a,
0x71,
0xb1,
0x85,
0x89,
0x06,
0xb6,
0xb5,
0x1f,
0x9f,
0xbf,
0xe4,
0xa5,
0xe8,
0xb8,
0xd4,
0x33,
0x78,
0x07,
0xc9,
0xa2,
0x0f,
0x00,
0xf9,
0x34,
0x96,
0x09,
0xa8,
0x8e,
0xe1,
0x0e,
0x98,
0x18,
0x7f,
0x6a,
0x0d,
0xbb,
0x08,
0x6d,
0x3d,
0x2d,
0x91,
0x64,
0x6c,
0x97,
0xe6,
0x63,
0x5c,
0x01,
0x6b,
0x6b,
0x51,
0xf4,
0x1c,
0x6c,
0x61,
0x62,
0x85,
0x65,
0x30,
0xd8,
0xf2,
0x62,
0x00,
0x4e,
0x6c,
0x06,
0x95,
0xed,
0x1b,
0x01,
0xa5,
0x7b,
0x82,
0x08,
0xf4,
0xc1,
0xf5,
0x0f,
0xc4,
0x57,
0x65,
0xb0,
0xd9,
0xc6,
0x12,
0xb7,
0xe9,
0x50,
0x8b,
0xbe,
0xb8,
0xea,
0xfc,
0xb9,
0x88,
0x7c,
0x62,
0xdd,
0x1d,
0xdf,
0x15,
0xda,
0x2d,
0x49,
0x8c,
0xd3,
0x7c,
0xf3,
0xfb,
0xd4,
0x4c,
0x65,
0x4d,
0xb2,
0x61,
0x58,
0x3a,
0xb5,
0x51,
0xce,
0xa3,
0xbc,
0x00,
0x74,
0xd4,
0xbb,
0x30,
0xe2,
0x4a,
0xdf,
0xa5,
0x41,
0x3d,
0xd8,
0x95,
0xd7,
0xa4,
0xd1,
0xc4,
0x6d,
0xd3,
0xd6,
0xf4,
0xfb,
0x43,
0x69,
0xe9,
0x6a,
0x34,
0x6e,
0xd9,
0xfc,
0xad,
0x67,
0x88,
0x46,
0xda,
0x60,
0xb8,
0xd0,
0x44,
0x04,
0x2d,
0x73,
0x33,
0x03,
0x1d,
0xe5,
0xaa,
0x0a,
0x4c,
0x5f,
0xdd,
0x0d,
0x7c,
0xc9,
0x50,
0x05,
0x71,
0x3c,
0x27,
0x02,
0x41,
0xaa,
0xbe,
0x0b,
0x10,
0x10,
0xc9,
0x0c,
0x20,
0x86,
0x57,
0x68,
0xb5,
0x25,
0x20,
0x6f,
0x85,
0xb3,
0xb9,
0x66,
0xd4,
0x09,
0xce,
0x61,
0xe4,
0x9f,
0x5e,
0xde,
0xf9,
0x0e,
0x29,
0xd9,
0xc9,
0x98,
0xb0,
0xd0,
0x98,
0x22,
0xc7,
0xd7,
0xa8,
0xb4,
0x59,
0xb3,
0x3d,
0x17,
0x2e,
0xb4,
0x0d,
0x81,
0xb7,
0xbd,
0x5c,
0x3b,
0xc0,
0xba,
0x6c,
0xad,
0xed,
0xb8,
0x83,
0x20,
0x9a,
0xbf,
0xb3,
0xb6,
0x03,
0xb6,
0xe2,
0x0c,
0x74,
0xb1,
0xd2,
0x9a,
0xea,
0xd5,
0x47,
0x39,
0x9d,
0xd2,
0x77,
0xaf,
0x04,
0xdb,
0x26,
0x15,
0x73,
0xdc,
0x16,
0x83,
0xe3,
0x63,
0x0b,
0x12,
0x94,
0x64,
0x3b,
0x84,
0x0d,
0x6d,
0x6a,
0x3e,
0x7a,
0x6a,
0x5a,
0xa8,
0xe4,
0x0e,
0xcf,
0x0b,
0x93,
0x09,
0xff,
0x9d,
0x0a,
0x00,
0xae,
0x27,
0x7d,
0x07,
0x9e,
0xb1,
0xf0,
0x0f,
0x93,
0x44,
0x87,
0x08,
0xa3,
0xd2,
0x1e,
0x01,
0xf2,
0x68,
0x69,
0x06,
0xc2,
0xfe,
0xf7,
0x62,
0x57,
0x5d,
0x80,
0x65,
0x67,
0xcb,
0x19,
0x6c,
0x36,
0x71,
0x6e,
0x6b,
0x06,
0xe7,
0xfe,
0xd4,
0x1b,
0x76,
0x89,
0xd3,
0x2b,
0xe0,
0x10,
0xda,
0x7a,
0x5a,
0x67,
0xdd,
0x4a,
0xcc,
0xf9,
0xb9,
0xdf,
0x6f,
0x8e,
0xbe,
0xef,
0xf9,
0x17,
0xb7,
0xbe,
0x43,
0x60,
0xb0,
0x8e,
0xd5,
0xd6,
0xd6,
0xa3,
0xe8,
0xa1,
0xd1,
0x93,
0x7e,
0x38,
0xd8,
0xc2,
0xc4,
0x4f,
0xdf,
0xf2,
0x52,
0xd1,
0xbb,
0x67,
0xf1,
0xa6,
0xbc,
0x57,
0x67,
0x3f,
0xb5,
0x06,
0xdd,
0x48,
0xb2,
0x36,
0x4b,
0xd8,
0x0d,
0x2b,
0xda,
0xaf,
0x0a,
0x1b,
0x4c,
0x36,
0x03,
0x4a,
0xf6,
0x41,
0x04,
0x7a,
0x60,
0xdf,
0x60,
0xef,
0xc3,
0xa8,
0x67,
0xdf,
0x55,
0x31,
0x6e,
0x8e,
0xef,
0x46,
0x69,
0xbe,
0x79,
0xcb,
0x61,
0xb3,
0x8c,
0xbc,
0x66,
0x83,
0x1a,
0x25,
0x6f,
0xd2,
0xa0,
0x52,
0x68,
0xe2,
0x36,
0xcc,
0x0c,
0x77,
0x95,
0xbb,
0x0b,
0x47,
0x03,
0x22,
0x02,
0x16,
0xb9,
0x55,
0x05,
0x26,
0x2f,
0xc5,
0xba,
0x3b,
0xbe,
0xb2,
0xbd,
0x0b,
0x28,
0x2b,
0xb4,
0x5a,
0x92,
0x5c,
0xb3,
0x6a,
0x04,
0xc2,
0xd7,
0xff,
0xa7,
0xb5,
0xd0,
0xcf,
0x31,
0x2c,
0xd9,
0x9e,
0x8b,
0x5b,
0xde,
0xae,
0x1d,
0x9b,
0x64,
0xc2,
0xb0,
0xec,
0x63,
0xf2,
0x26,
0x75,
0x6a,
0xa3,
0x9c,
0x02,
0x6d,
0x93,
0x0a,
0x9c,
0x09,
0x06,
0xa9,
0xeb,
0x0e,
0x36,
0x3f,
0x72,
0x07,
0x67,
0x85,
0x05,
0x00,
0x57,
0x13,
0x95,
0xbf,
0x4a,
0x82,
0xe2,
0xb8,
0x7a,
0x14,
0x7b,
0xb1,
0x2b,
0xae,
0x0c,
0xb6,
0x1b,
0x38,
0x92,
0xd2,
0x8e,
0x9b,
0xe5,
0xd5,
0xbe,
0x0d,
0x7c,
0xdc,
0xef,
0xb7,
0x0b,
0xdb,
0xdf,
0x21,
0x86,
0xd3,
0xd2,
0xd4,
0xf1,
0xd4,
0xe2,
0x42,
0x68,
0xdd,
0xb3,
0xf8,
0x1f,
0xda,
0x83,
0x6e,
0x81,
0xbe,
0x16,
0xcd,
0xf6,
0xb9,
0x26,
0x5b,
0x6f,
0xb0,
0x77,
0xe1,
0x18,
0xb7,
0x47,
0x77,
0x88,
0x08,
0x5a,
0xe6,
0xff,
0x0f,
0x6a,
0x70,
0x66,
0x06,
0x3b,
0xca,
0x11,
0x01,
0x0b,
0x5c,
0x8f,
0x65,
0x9e,
0xff,
0xf8,
0x62,
0xae,
0x69,
0x61,
0x6b,
0xff,
0xd3,
0x16,
0x6c,
0xcf,
0x45,
0xa0,
0x0a,
0xe2,
0x78,
0xd7,
0x0d,
0xd2,
0xee,
0x4e,
0x04,
0x83,
0x54,
0x39,
0x03,
0xb3,
0xc2,
0xa7,
0x67,
0x26,
0x61,
0xd0,
0x60,
0x16,
0xf7,
0x49,
0x69,
0x47,
0x4d,
0x3e,
0x6e,
0x77,
0xdb,
0xae,
0xd1,
0x6a,
0x4a,
0xd9,
0xd6,
0x5a,
0xdc,
0x40,
0xdf,
0x0b,
0x66,
0x37,
0xd8,
0x3b,
0xf0,
0xa9,
0xbc,
0xae,
0x53,
0xde,
0xbb,
0x9e,
0xc5,
0x47,
0xb2,
0xcf,
0x7f,
0x30,
0xb5,
0xff,
0xe9,
0xbd,
0xbd,
0xf2,
0x1c,
0xca,
0xba,
0xc2,
0x8a,
0x53,
0xb3,
0x93,
0x30,
0x24,
0xb4,
0xa3,
0xa6,
0xba,
0xd0,
0x36,
0x05,
0xcd,
0xd7,
0x06,
0x93,
0x54,
0xde,
0x57,
0x29,
0x23,
0xd9,
0x67,
0xbf,
0xb3,
0x66,
0x7a,
0x2e,
0xc4,
0x61,
0x4a,
0xb8,
0x5d,
0x68,
0x1b,
0x02,
0x2a,
0x6f,
0x2b,
0x94,
0xb4,
0x0b,
0xbe,
0x37,
0xc3,
0x0c,
0x8e,
0xa1,
0x5a,
0x05,
0xdf,
0x1b,
0x2d,
0x02,
0xef,
0x8d
};

/// <summary>
/// A list of the available asset types the game supports.
/// </summary>
static const char* kinectSports_AssetArray[] = {
	"grammar",
	"texture",
	"anim",
	"cant_reuse_see_below01",
	"model",
	"havok",
	"animevents",
	"cant_reuse_see_below02",
	"cutscene",
	"cutsceneevents",
	"cant_reuse_see_below03",
	"misc",
	"cant_reuse_see_below04",
	"marker",
	"callout",
	"aidlist",
	"cant_reuse_see_below05",
	"loctext",
	"cant_reuse_see_below06",
	"cant_reuse_see_below07",
	"cant_reuse_see_below08",
	"cant_reuse_see_below09",
	"font",
	"tutorial",
	"cant_reuse_see_below10",
	"script",
	"cant_reuse_see_below11",
	"fxemitter",
	"fxparticle",
	"fxrumble",
	"fxcamshake",
	"objparams",
	"animtable",
	"cant_reuse_see_below12",
	"cant_reuse_see_below13",
	"scripttable",
	"cant_reuse_see_below14",
	"cant_reuse_see_below15",
	"cant_reuse_see_below16",
	"cant_reuse_see_below17",
	"cant_reuse_see_below18",
	"cant_reuse_see_below19",
	"cant_reuse_see_below20",
	"cant_reuse_see_below21",
	"cant_reuse_see_below22",
	"cant_reuse_see_below23",
	"cant_reuse_see_below24",
	"cant_reuse_see_below25",
	"cant_reuse_see_below26",
	"cant_reuse_see_below27",
	"cant_reuse_see_below28",
	"cant_reuse_see_below29",
	"cant_reuse_see_below30",
	"cant_reuse_see_below31",
	"xmv",
	"luascript",
	"cant_reuse_see_below32",
	"cant_reuse_see_below33",
	"cant_reuse_see_below34",
	"cant_reuse_see_below35",
	"cant_reuse_see_below36",
	"cant_reuse_see_below37",
	"cant_reuse_see_below38",
	"cant_reuse_see_below39",
	"cant_reuse_see_below40",
	"vertexshader",
	"pixelshader",
	"dll",
	"cant_reuse_see_below41",
	"gpuparticleeffect",
	"cant_reuse_see_below42",
	"cant_reuse_see_below43",
	"cant_reuse_see_below44",
	"cant_reuse_see_below45",
	"3dgpuparticleeffect",
	"compositeeffect",
	"cant_reuse_see_below46",
	"ddstexture",
	"cant_reuse_see_below47",
	"bundle",
	"streambundle",
	"cant_reuse_see_below48",
	"cant_reuse_see_below49",
	"cant_reuse_see_below50",
	"cant_reuse_see_below51",
	"cant_reuse_see_below52",
	"cant_reuse_see_below53",
	"sport",
	"crowd",
	"team",
	"stadium",
	"assetref",
	"formation",
	"gesture",
	"cant_reuse_see_below54",
	"cant_reuse_see_below55",
	"scenecontroller",
	"wwiseproject",
	"shader",
	"skeletonrecording",
	"cant_reuse_see_below56",
	"bundlelookup",
	"soundscape",
	"cant_reuse_see_below57",
	"cant_reuse_see_below58",
	"cant_reuse_see_below59",
	"gfxmovie",
	"xavatarasset",
	"costume",
	"cant_reuse_see_below60",
	"preset",
	"character",
	"havokanimation",
	"havokbehavior",
	"xavatar",
	"cutscenecomposite",
	"entity",
	"component",
	"componentupdatepolicy",
	"componentmanager",
	"commentary",
	"sportmanavatar", // End of KS1
	"shinobiinstance", // Start of KS:S2
	"shinobischema",
	"speedtree",
	"speedtreemodel",
	"speedtreetexture",
	"havokmodelrig",
	"contentwrapper",
	"texturepack",
	"mascotwrapper",
	"text",
	"skeletoncontext", // End of KS:S2
	"max"
};

/// <summary>
/// A list of the available asset types the game supports.
/// </summary>
static const char* nutsNBolts_AssetArray[] = {
	"vehicle", // 0x00
	"texture", // 0x01
	"anim",
	"pfont",
	"model", // 0x04
	"havok",
	"animevents",
	"pathengine",
	"cutscene",
	"cutsceneevents",
	"movie",
	"misc", // 0x0B
	"actorgoals",
	"marker", // 0x0D
	"callout",
	"aidlist",
	"accessorymodel",
	"loctext", // 0x11
	"xwavebank",
	"xwavebankloc",
	"avatarhavokdata",
	"xcuelist", // 0x15
	"font",
	"vehicleblockdata",
	"astarregion",
	"script", // 0x19
	"actorattribs",
	"fxemitter",
	"fxparticle",
	"fxrumble",
	"fxcamshake",
	"objparams",
	"animtable",
	"attackdata",
	"hitreaction",
	"scripttable",
	"statetable",
	"livesessionparams",
	"livetemplate",
	"lightprobes",
	"uimenuitems",
	"uipageselect",
	"xuipackage", // 0x2A
	"xuicachefile", // 0x2B
	"xuiscene",
	"xuiskin",
	"xuifont",
	"xuiloadlist",
	"xuiextension",
	"truetypefont",
	"entrypoint",
	"taggroup",
	"vincedata",
	"xlsdata",
	"xmv",
	"luascript",
	"astar",
	"testingtasks",
	"actionxls",
	"action",
	"skeleton",
	"challenge",
	"pip",
	"turningcircle",
	"modelextras",
	"vertexshader", // 0x41
	"pixelshader", // 0x42
	"dialog",
	"chardata",
	"gpuparticleeffect",
	"cutcam",
	"blobsdropleteffect",
	"explosioneffect",
	"garagetutorial",
	"3dgpuparticleeffect",
	"compositeeffect",
	"bundlebodge",
	"ddstexture",
	"pathenginepreprocess",
	"bundle", // 0x4F
	"streambundle", // 0x50
	"replay",
	"aidfilter",
	"xuifontcachemeta",
	"xuifontcachefont",
	"multiplayerseries"
};

/// <summary>
/// A list of the available asset types Viva Pinata: Trouble in Paradise supports.
/// </summary>
static const char* troubleInParadise_AssetArray[] = {
	"vehicle", // 0x00
	"texture", // 0x01
	"anim",
	"pfont",
	"model", // 0x04
	"animevents",
	"expression",
	"cutscene",
	"cutsceneevents",
	"movie",
	"misc",
	"actorgoals",
	"marker",
	"callout",
	"aidlist",
	"accessorymodel",
	"loctext",
	"xwavebank",
	"xsoundbank",
	"camera",
	"xcuelist",
	"font",
	"vehicleblock",
	"xwavebankloc",
	"script",
	"actorattribs",
	"fxemitter",
	"fxparticle",
	"fxrumble",
	"fxcamshake",
	"objparams",
	"animtable",
	"attackdata",
	"hitreaction",
	"scripttable",
	"statetable",
	"savegamepinata"
	"livesessionparams",
	"livetemplate",
	"gardenfeature",
	"uimenuitems",
	"statspinata",
	"reqspinata",
	"bifspecpinata",
	"uipageselect",
	"xuipackage",
	"xuicachefile",
	"xuiscene",
	"xuiskin",
	"xuifont",
	"xuiloadlist",
	"xuiextension",
	"ttfont",
	"entrypoint",
	"taggroup",
	"vincedata",
	"xenontv",
	"xlsdata",
	"xglobalsettings",
	"luascript",
	"astar",
	"testingtasks",
	"scriptpinata",
	"actionxls",
	"action",
	"skeleton",
	"challenge",
	"pip",
	"turningcircle",
	"modelextras",
	"interruptmethods",
	"fontcacheabc",
	"fontcachesbm"
};

static const char* assetSystemType_Xbox = "XBOX_v1";
static const char* assetSystemType_XenonBeta = "XENONBETA_v1";

static void assetGetTypeFromString(char* aid, char* outStr) {
	int32_t currPos = 0;
	char currChr = *aid;
	char* tmpAid = aid;

	if (currChr != '\0') {
		tmpAid = aid;
		do {
			if (currChr == '_' || currChr == ' ') break; // Check if our current character is '_' (for part of the aid) or ' ' (if we're at the end of the aid)
			tmpAid[outStr - aid] = currChr;
			tmpAid = tmpAid + 1;
			currPos = currPos + 1;
			currChr = *tmpAid;
		} while (currChr != '\0');
	}

	outStr[currPos] = '\0';
}

static int32_t GetAssetIDFromType(char* type) {
	int32_t iVar4 = 0;
	char iVar5[64];
	char* paVar3 = {};

	do {
		strcpy(iVar5, nutsNBolts_AssetArray[iVar4]);
		if (strncmp(type, iVar5, strlen(iVar5) - 1) == 0) {
			return iVar4;
		}
		iVar4 = iVar4 + 1;
		if (iVar4 > 0x55) {
			return 0x56;
		}
	} while (true);
}

static int32_t GetAssetIDFromType_KinectSports(char* type) {
	int32_t iVar4 = 0;
	char iVar5[64];
	char* paVar3 = {};

	do {
		strcpy(iVar5, kinectSports_AssetArray[iVar4]);
		if (strncmp(type, iVar5, strlen(iVar5) - 1) == 0) {
			return iVar4;
		}
		iVar4 = iVar4 + 1;
		if (iVar4 >= 133) {
			return 133;
		}
	} while (true);
}

// Gets the type ID from the array of available types found in Trouble In Paradise.
static int32_t GetAssetIDFromType_TroubleInParadise(char* type) {
	int32_t iVar4 = 0;
	char iVar5[64];
	char* paVar3 = {};

	do {
		strcpy(iVar5, troubleInParadise_AssetArray[iVar4]);
		if (strcmp(type, iVar5) == 0) {
			return iVar4;
		}
		iVar4 = iVar4 + 1;
		if (iVar4 >= 0x48) {
			return 0x48;
		}
	} while (true);
}

static char* assetGetAidStringFromPath(char* str) {
	char* uberPtr = strstr(str, "UberRoot");
	if (!uberPtr) return str;

	char* sec1 = uberPtr + 9;
}

static int32_t assetGetTypeIDFromPath(char* str) {
	char* uberPtr = strstr(str, "UberRoot");
	if (!uberPtr) return 0;

	char* sec1 = uberPtr + 9;
	if (strncmp(sec1, "loc", 3) == 0) return 0x11;
	if (strncmp(sec1 + 4, "text", 4) == 0) return 0x11;
}

/// <summary>
/// Retrieves an uint32_t from a byte array at the position provided.
/// </summary>
/// <param name="initialPosition"></param>
/// <returns></returns>
static uint32_t getIntFromHashArray(int32_t initialPosition) {
	uint32_t initialVal1 = typed_HashArray[initialPosition];
	uint32_t initialVal2 = typed_HashArray[initialPosition + 1];
	uint32_t initialVal3 = typed_HashArray[initialPosition + 2];
	uint32_t initialVal4 = typed_HashArray[initialPosition + 3];

	uint32_t val = initialVal1;
	val = val + (initialVal2 << 8);
	val = val + (initialVal3 << 16);
	val = val + (initialVal4 << 24);

	//printf("Final Value -> %08x\n", val);

	return val;
}

/// <summary>
/// Creates a valid hash used for loctext files from the passed-in tag.
/// </summary>
/// <param name="str"></param>
/// <returns>The hashed value, stored as an unsigned short.</returns>
static uint16_t locHashElfHash16(char* str)
{
	uint16_t hash = 0;
	char* strPtr = str;
	char chr;
	while (chr = *strPtr, chr != 0) {
		strPtr = strPtr + 1;
		hash = hash * 0x21 + chr;
	}
	return hash;
}

/// <summary>
/// Generates a four-byte hash from the provided string.
/// <para>The ones generated by this function are valid for Banjo-Kazooie: Nuts and Bolts and Kinect Sports.</para>
/// </summary>
/// <param name="str"></param>
/// <returns>An unsigned integer containing the hash.</returns>
static uint32_t assetIdGetHash_Typed(char* str) {
	if (VERBOSE_PRINTOUT) printf("Inserted file %s\n", str);

	if (*str == '\0') {
		printf("A blank string has been used for assetIdGetHash_Typed(), this won't do anything.\n", str);
		return 0;
	}

	uint32_t val = 0;
	uint32_t shift = 0;
	uint32_t valShift = 0;

	char* curVal = str;
	char type[64];
	int32_t adjustedIdx = 0;

	// Check if the string we're reading starts with "aid_". This has special conditions.
	if (str[0] == 'a' && str[1] == 'i' && str[2] == 'd' && str[3] == '_') {
		// Sets the string position to the type section. (E.g. model, texture, loctext...)
		curVal = str + 4;

		// Gets the type from the provided string.
		assetGetTypeFromString(curVal, type);
		if (VERBOSE_PRINTOUT) printf("Aid Type -> \"%s\"\n", type);

		// Gets the type ID from the type string.
		int32_t idx = GetAssetIDFromType(type);
		if (VERBOSE_PRINTOUT) printf("Aid ID -> %d\n", idx);

		// Shift the retrieved value as we will be appending it to our hash.
		adjustedIdx = (idx & 0xFF) << 0x18;
		if (VERBOSE_PRINTOUT) printf("Type -> %08x\n", adjustedIdx);

		// Set the string position to the domain section. (For Nuts & Bolts, should be "banjox")
		curVal = str + 4 + strlen(type) + 1;
		if (VERBOSE_PRINTOUT) printf("%s\n", curVal);

		// Now we can move on to generating the hash.
	}

	// Also check if the string we're reading begins with "AMID_", this is for Kinect Sports.
	if (str[0] == 'A' && str[1] == 'M' && str[2] == 'I' && str[3] == 'D' && str[4] == '_') {
		// Sets the string position to the type section. (E.g. model, texture, loctext...)
		curVal = str + 9;

		// Gets the type from the provided string.
		assetGetTypeFromString(curVal, type);
		if (VERBOSE_PRINTOUT) printf("Aid Type -> \"%s\"\n", type);

		// Gets the type ID from the type string.
		int32_t idx = GetAssetIDFromType(type);
		if (VERBOSE_PRINTOUT) printf("Aid ID -> %d\n", idx);

		// Shift the retrieved value as we will be appending it to our hash.
		adjustedIdx = (idx & 0xFF) << 0x18;
		if (VERBOSE_PRINTOUT) printf("Type -> %08x\n", adjustedIdx);

		// Set the string position to after the identifier and type.
		curVal = str + 9 + strlen(type) + 1;
		if (VERBOSE_PRINTOUT) printf("%s\n", curVal);

		// Now we can move on to generating the hash.
	}

	unsigned char currChar = *curVal;
	uint32_t hash = 0xFFFFFFFF;

	// Loop until we hit a null-terminating char to get our hash.
	while (currChar != '\0') {
		// Increment the string.
		curVal++;

		if (VERBOSE_PRINTOUT) {
			printf("Current Hash -> %08x | ", hash);
			printf("Curr Char -> %c | ", currChar);
		}

		// Mask out the first byte of the hash and XOR it with the current character in the string.
		val = (hash & 0x000000FF) ^ currChar;

		if (VERBOSE_PRINTOUT) printf("Value -> %d | ", val);

		// Shift the current hash right by 8 and mask out.
		shift = (hash >> 8) & 0x00FFFFFF;

		if (VERBOSE_PRINTOUT) printf("Shift -> %d | ", shift);

		// Shift our current value by 2 bytes to the left.
		valShift = val << 2;

		if (VERBOSE_PRINTOUT) {
			printf("Shifted Val -> %d | ", valShift);
			printf("Hash Arr Val -> %u | ", flipEndian(getIntFromHashArray((int32_t)valShift)));
		}
		

		// Get an integer from an array of bytes, flip it and XOR by our shift mask.
		hash = flipEndian(getIntFromHashArray((int32_t)valShift)) ^ shift;

		if (VERBOSE_PRINTOUT) {
			printf("Hash Value -> %u (%08X) ", hash, hash);
			printf("\n");
		}

		// Get the next character in the string and repeat until we are done.
		currChar = *curVal;
	}

	// Finally, append our type ID to the hash.
	uint32_t finalVal = hash & 0x00ffffff | adjustedIdx;

	if (VERBOSE_PRINTOUT) printf("Final Hash -> %08x\n", finalVal);

	// And now, we return our hash.
	return finalVal;
}

/// <summary>
/// Generates a 64-bit hash from the provided string.
/// <para>The ones generated by this function are valid for Viva Pinata: Trouble in Paradise.</para>
/// </summary>
/// <param name="str"></param>
/// <returns>An unsigned 64-bit value containing the hash.</returns>
static uint64_t assetIdGetHash_BaseExt(char* str) {
	if (VERBOSE_PRINTOUT) printf("Inserted file %s\n", str);

	if (*str == '\0') {
		printf("A blank string has been used for assetIdGetHash_BaseExt(), this won't do anything.\n");
		return 0;
	}

	uint64_t val = 0;
	uint64_t shift = 0;
	uint64_t valShift = 0;

	uint64_t adjustedIdx = 0;

	char* curVal = str;
	char type[64];

	// Check if the string we're reading starts with "aid_". This has special conditions.
	if (str[0] == 'a' && str[1] == 'i' && str[2] == 'd' && str[3] == '_') {
		// Sets the string position to the type section. (E.g. model, texture, loctext...)
		curVal = str + 4;

		// Gets the type from the provided string.
		assetGetTypeFromString(curVal, type);

		// Gets the type ID from the type string.
		uint64_t idx = GetAssetIDFromType_TroubleInParadise(type);

		int32_t offs = 4 + (strlen(type) + 1);

		// Shift the retrieved value as we will be appending it to our hash.
		adjustedIdx = idx << 57;

		// Set the string position to after the asset domain.
		if (strstr(str, "pinata") != 0 || strstr(str, "common") != 0) {
			offs += 5;
		}
		curVal = str + offs;

		// Now we can move on to generating the hash.
	}

	unsigned char currChar = *curVal;
	uint64_t hash = 0xFFFFFFFFFFFFFFFF;

	// Loop until we hit a null-terminating char to get our hash.
	while (currChar != '\0') {
		// Increment the string.
		curVal++;

		// Convert from lower case to upper case.
		currChar = currChar & 0xDF;

		// Mask out the first byte of the hash and XOR it with the current character in the string.
		val = (hash & 0x00000000000000FF) ^ currChar;

		// Shift the current hash right by 8 and mask out.
		shift = (hash >> 8) & 0x00FFFFFFFFFFFFFF;

		// Shift our current value by 2 bytes to the left.
		valShift = val << 2;

		// Get an integer from an array of bytes, flip it and XOR by our shift mask.
		hash = flipEndian((uint64_t)getIntFromHashArray((int32_t)valShift)) ^ shift;

		// Get the next character in the string and repeat until we are done.
		currChar = *curVal;
	}

	// Finally, append our adjusted type ID to the hash.
	uint64_t finalVal = adjustedIdx | hash & 0x1ffffffffffffff;

	if (VERBOSE_PRINTOUT) printf("Hash -> 0x%016I64x\n", finalVal);
	
	// And now, we return our hash.
	return finalVal;
}

/// <summary>
/// Generates a four-byte hash from the provided string.
/// <para>The ones generated by this function are valid for Grabbed by the Ghoulies and Viva Pinata.</para>
/// </summary>
/// <param name="str"></param>
/// <returns>An unsigned integer containing the hash.</returns>
static uint32_t assetIdGetHash_Base(char* str) {
	if (VERBOSE_PRINTOUT) printf("Inserted file %s\n", str);

	if (*str == '\0') {
		printf("A blank string has been used for assetIdGetHash_Base(), this won't do anything.\n");
		return 0;
	}

	uint32_t val = 0;
	char* curVal = str;

	// Check if the string we're reading starts with "aid_".
	if (str[0] == 'a' && str[1] == 'i' && str[2] == 'd' && str[3] == '_') {
		// Sets the string position to the type section. (E.g. model, texture, loctext...)
		curVal = str + 4;
	}

	unsigned char currChar = *curVal;
	uint32_t hash = 0;

	// Loop until we hit a null-terminating char to get our hash.
	while (currChar != '\0') {
		curVal++;

		if (VERBOSE_PRINTOUT) printf("Current Hash -> %08x | ", hash);

		if (VERBOSE_PRINTOUT) printf("Curr Char -> %c | ", currChar);

		hash = hash * 0x10 + (currChar & 0xdf);

		val = hash & 0xf0000000;

		if (VERBOSE_PRINTOUT) printf("Value -> %u | ", val);
		
		if (val != 0) {
			hash = hash ^ (val | val >> 0x18);
		}

		if (VERBOSE_PRINTOUT) printf("\n");

		currChar = *curVal;
	}

	if (VERBOSE_PRINTOUT) printf("Final Hash -> %08x\n", hash);

	// And now, we return our hash.
	return hash;
}

static bool IsValidTextureFile(char* fileName) {
	// First of all, check the asset type.
	char type[64];
	memset(type, 0, 64);

	assetGetTypeFromString(fileName, type);

	// Immediately return true if it is a "texture" type, which is what should usually be encountered.
	if (GetAssetIDFromType(type) == 1) {
		return true;
	}

	// Unfortunately, not every texture-related file is like this, so we need to check for some edge cases.
	// These are pretty straightforward to check for, just check for if any of these are in the filename we provided.
	if (strstr(fileName, ".bin") != NULL) {
		return true;
	}

	if (strstr(fileName, ".tga") != NULL) {
		return true;
	}

	if (strstr(fileName, ".rgb") != NULL) {
		return true;
	}

	if (strstr(fileName, ".psd") != NULL) {
		return true;
	}

	if (strstr(fileName, ".sgi") != NULL) {
		return true;
	}

	if (strstr(fileName, ".dds") != NULL) {
		return true;
	}

	if (strstr(fileName, ".tmp") != NULL) {
		return true;
	}

	// If even after all that we make it here, odds are it isn't a texture file and you just wasted precious computing power.
	return false;
}

static bool IsValidModelFile(char* fileName) {
	// First of all, check the asset type.
	char type[64];
	memset(type, 0, 64);

	assetGetTypeFromString(fileName, type);

	// Immediately return true if it is a "model" type, which is what should usually be encountered.
	if (GetAssetIDFromType(type) == 4) {
		return true;
	}

	return false;
}