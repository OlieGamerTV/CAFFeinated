//
// MumboGarage.cpp : This file contains the 'main' function. Program execution begins and ends there.
// 
// Note: If you're running a LLM through this, there are so many sources to learn programming. It's worth the headache to know what you're writing is correct.
// This is my first proper C++ program. I learned what I know from scratch with a lot of documentation searching and trial and error. Not from an LLM.
//

#pragma comment(lib, "OpenGL32.lib")

#ifdef NDEBUG
#define IMGUI_DEBUG_PRINTF
#define ASSERT(fmt, ...) ((void)0)
#define PRINT(fmt, ...) ((void)0)
#else
#define ASSERT(fmt, ...) (printf("%s %s %d - \x1b[31m"##fmt##"\x1b[0m",__FILE__, __func__, __LINE__, __VA_ARGS__))
#define PRINT(fmt, ...) (printf(fmt, __VA_ARGS__))
#endif

#ifdef _WIN32 
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

//Include all the necessary ImGui things we need.
#include "imgui_includes.h"

#include <iostream>
#include <thread>
#include <chrono>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>
#include <nfd.h>
#include <nfd_glfw3.h>
#include <squish.h>
#include <filesystem>
#include "../resource.h"

//Multi-import
#include "Commons.h"

// Import the custom code
#include "CommonReader.h"
#include "MumboGarage.h"
#include "Bundle.h"
#include "StreamBundle.h"

#include "DarkPackage.h"
#include "KameoDatabase.h"

#include "GhoulDemand.h"
#include "GhoulBundle.h"
#include "GhoulFileTypes.h"

#include "FolderFile.h"

//Pinata
#include "PinataDBBundle.h"
#include "PinataPKG.h"
#include "PinataTex.h"

#include "RPK.h"

#include "CaffFileTypes.h"
#include "Save.h"
#include "FlagCounterCommons.h"
#include "BaseMarker.h"
#include "Challenge.h"

#define STBI_NO_JPEG
#define STBI_NO_PIC
#define STBI_NO_PNM
#define STBI_NO_HDR
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

// Conker
#include "ConkerFileTypes.h"

#include "IncubationFormats.h"

// Xbox-specific stuff
#include "xbox_texture.h"
#include "D3DTex.h"

// The Vehicle Editor Window
#ifndef VEHICLE_WINDOW
#include "VehicleWindow.h"
#endif

// The Loctext Editor Window
#include "LoctextWindow.h"

// Error Message Handler
#ifndef MSG_WINDOW
#include "MessageHandle.h"
#endif

#ifndef MARKER_WINDOW
#include "MarkerWindow.h"
#endif

#ifndef SCRIPT_WINDOW
#include "ScriptWindow.h"
#endif

#include "LoadingProcess.h"


// Permanent reference to the window so it can be fetched from anywhere.
GLFWwindow* window;

// The filename of the currently opened file.
char currentFileName[MAX_PATH];

//commandline biz
int argCount = 0;
char* args[10];

// Designates which file type is currently open.
static SupportedFileType fileType = SupportedFileType::NONE;
static BundleFile bundleFile;
static StreamBundle streamBundleFile;
static GhoulDemand ghoulDemandFile;
static GhoulBundle ghoulBundleFile;
static DBBundle PinataDbBundleFile;
static Pinata::PKGFile PinataPKGFile;
static RPKFile rpkFile;
static FolderFile folderFile;

// Various file allocations;
static int32_t assetType = -1;
static int32_t fileIdx = -1;
static int32_t fileId = -1;
static Texture* activeTex;
static Manifest* activeManifest;
static Script* activeScript;
static SaveData* activeSave;
static Pinata::dbTexture_s activePinataTex;

uint64_t duration = 0;
bool isTimerCounting = false;

// Dark Package
static DarkPackageFile activeDarkPackageFile;

// Kameo Database
static KameoDBFile activeKameoDBFile;

// Conker File Types
static ConkerTextureFile activeXboxTex;
static ConkerPackage activeConkerPackage;

static TextureFile* activeGhoulTex;
GLuint tempTexInt = -1;

Incubation::AssetInventory assetInv;

BundleSetup bundleSetup;

bool isTexSetup = false;

GLuint RC_PNG_ANIMICON = -1;
GLuint RC_PNG_AUDIOICON = -1;
GLuint RC_PNG2 = -1;
GLuint RC_PNG_VEHICON = -1;
GLuint RC_PNG_VEHBLOCKICON = -1;
GLuint RC_PNG_LISTICON = -1;
GLuint RC_PNG_CHALICON = -1;
GLuint RC_PNG_HAVOKICON = -1;
GLuint RGBA_TEST = -1;
GLuint DXT1_TEST = -1;
GLuint DXT3_TEST = -1;

// The ImGuiWindow
static ImGuiGarageWindow imGuiWindowInfo;

// For release builds (Where you just need the window)
#ifdef _WIN32
int32_t APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int32_t nCmdShow) {

	// We only support one file loaded at a time, sorgee
	printf("cmd %s\n", lpCmdLine);
	if (lpCmdLine != nullptr && lpCmdLine[0] != '\0') {
		argCount = 1;
		char* thing = (char*)malloc(strlen(lpCmdLine) + 1);
		memset(thing, 0, strlen(lpCmdLine) + 1);
		strncpy(thing, lpCmdLine + 1, strlen(lpCmdLine) - 2);
		args[0] = thing;
	}
	return mainWindowCode();
}
#endif

// For debug builds or any existing non-Windows platforms ig (Where we need a console to debug stuff)
int32_t main(int argc, char** argv) {
	// We only support one file loaded at a time, sorgee
	if (argc > 1) {
		argCount = 1;
		args[0] = argv[1];
		printf("cmd %s\n", argv[1]);
	}
	return mainWindowCode();
}

/// <summary>
/// The main set up and loop of the GLFW Window.
/// </summary>
/// <returns></returns>
int32_t mainWindowCode() {
	glfwInit();

	// Establish all our window hints.
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);

	// Set the locale, this is needed for the wide-char/multi-byte conversions.
	if (!setlocale(LC_ALL, "en_US.UTF-8"))
	{
		ASSERT("An error occured while trying to set the locale. Error Code 0x%08X\n", errno);
		return errno;
	}

	float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor()); // Valid on GLFW 3.3+ only
	window = glfwCreateWindow((int)(1280 * main_scale), (int)(800 * main_scale), "CAFFeinated", NULL, NULL);
	if (window == NULL)
	{
		ASSERT("Failed to create GLFW window\n");
		//std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	if (glfwExtensionSupported("GLX_EXT_swap_control_tear")) {
		glfwSwapInterval(1); // Enable vsync
	}
	glfwSetWindowSizeLimits(window, 960 * main_scale, 600 * main_scale, GLFW_DONT_CARE, GLFW_DONT_CARE); // Set a minimum size for the window. Don't care for maximum.

	// Setup our icons for the window.
	GLFWimage images[2];
	images[0] = LoadResourceImageToGLFWImage(IDB_PNG8, L"PNG"); // Small Icon
	images[1] = LoadResourceImageToGLFWImage(IDB_PNG9, L"PNG"); // Large Icon
	glfwSetWindowIcon(window, 2, images);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		ASSERT("Failed to initialize GLAD");
		return -1;
	}

	glViewport(0, 0, 1280 * main_scale, 800 * main_scale);

	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls

	imGuiWindowInfo.defFont = io.Fonts->AddFontDefaultVector();

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(window, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
	ImGui_ImplOpenGL3_Init();

	// Preload all our icon PNGs so we can use them whenever.
	RC_PNG_ANIMICON = LoadResourceImage(IDB_PNG1, L"PNG");
	RC_PNG2 = LoadResourceImage(IDB_PNG2, L"PNG");
	RC_PNG_VEHICON = LoadResourceImage(IDB_PNG3, L"PNG");
	RC_PNG_VEHBLOCKICON = LoadResourceImage(IDB_PNG4, L"PNG");
	RC_PNG_AUDIOICON = LoadResourceImage(IDB_PNG5, L"PNG");
	RC_PNG_LISTICON = LoadResourceImage(IDB_PNG6, L"PNG");
	RC_PNG_CHALICON = LoadResourceImage(IDB_PNG7, L"PNG");
	RC_PNG_HAVOKICON = LoadResourceImage(IDB_PNG10, L"PNG");

	LoadResourceFont(IDR_FONT1, RT_FONT, 1.25f); // Japanese Font (NotoSansJP)
	LoadResourceFont(IDR_FONT2, RT_FONT, 1.25f); // Korean Font (NotoSansKR)

	imGuiWindowInfo.search = new char[128];
	GetVehicleEditorWindowParameters()->vehicleBlockAddParams.outputPath = (char*)malloc(MAX_PATH);
	memset(imGuiWindowInfo.search, 0, 128);
	getLoctextWindowParams()->loctextFilePath = new char[MAX_PATH];
	memset(currentFileName, 0, MAX_PATH);

	NFD_Init();

	// Do an initial setup of the display scaling for fonts.
	ImGui::GetStyle().FontSizeBase = 13.f;
	ImGui::GetStyle().FontScaleDpi = main_scale;

	// Setup some callbacks
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetWindowPosCallback(window, framebuffer_pos_callback);
	glfwSetWindowRefreshCallback(window, window_refresh_callback);
	glfwSetDropCallback(window, drop_callback);

	// If we've launched with a file, load it in by default.
	if (argCount > 0) {
		DetermineAndLoadFileType(args[0]);
	}

	// The main loop
	while (!glfwWindowShouldClose(window))
	{
		try {
			processInput(window);
			glfwPollEvents();

			drawWindow();
			glfwSwapBuffers(window);
		}
		catch (std::exception e) {
			FireMessageF("Program Error", "An error occured in the window.\n%s\n", ErrorType_Info, e.what());
			//glfwSetWindowShouldClose(window, true);
		}
		catch (...) {
			FireMessage("Program Error", "An unknown error occured in the executable.\n", ErrorType_Info);
			//glfwSetWindowShouldClose(window, true);
		}
	}

	NFD_Quit();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();

	ImGui::DestroyContext();

	disposeAndCloseActiveFile();

	glfwTerminate();
	return errno;
}

/// <summary>
/// Contains the code needed to render the window.
/// </summary>
void drawWindow() {
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();

	// To accomodate for different display scaling settings
	float main_scale = ImGui_ImplGlfw_GetContentScaleForWindow(window);
	ImGui::GetStyle().FontScaleDpi = main_scale;

	ImGui::NewFrame();
	handleKeyboardShortcuts();

	buildBaseImGuiWindow();
	buildTitleBar();

	// Rendering
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	// (Your code clears your framebuffer, renders your other stuff etc.)
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// ImGui Windows

// Builds the base for the ImGui window.
void buildBaseImGuiWindow() {
	IM_ASSERT(ImGui::GetCurrentContext() != NULL && "Missing Dear ImGui context. Refer to examples app!");

	// Verify ABI compatibility between caller code and compiled version of Dear ImGui. This helps detects some build issues.
	IMGUI_CHECKVERSION();

	if (imGuiWindowInfo.db_ShowImGuiDemo) {
		ImGui::ShowDemoWindow(&imGuiWindowInfo.db_ShowImGuiDemo);
	}

	if (imGuiWindowInfo.db_showMetrics) {
		ImGui::ShowMetricsWindow(&imGuiWindowInfo.db_showMetrics);
	}

	if (GetVehicleEditorWindowParameters()->showVehicleEditor) {
		DisplayVehicleEditorBaseWindow();
	}

	if (getLoctextWindowParams()->showLoctextEditor) {
		DisplayLoctextEditorBaseWindow();
	}

	if (imGuiWindowInfo.showSaveEditor) {
		DisplaySaveEditorBaseWindow();
	}

	if (GetMarkerEditorWindowParameters()->showMarkerEditor) {
		DisplayMarkerEditorBaseWindow();
	}

	if (GetScriptEditorWindowParameters()->showScriptEditor) {
		DisplayScriptEditorBaseWindow();
	}

	if (imGuiWindowInfo.showSearch) {
		ShowSearchMenu();
	}

	if (IsLoadingPromptWidgetOpen()) {
		OpenLoadingPromptWidget();
	}
	
	if (IsLoadingBarPromptWidgetOpen()) {
		OpenLoadingBarPromptWidget();
	}

	if (IsMessagePromptShowing()) {
		DisplayMessageWindow();
	}

	buildMainWindow();

	if (imGuiWindowInfo.addRefToStreamed) {
		ImGui::OpenPopup("Add Reference");
		if (streamBundleFile.addStreamedReference(&imGuiWindowInfo.addRefToStreamed)) {
			bundleSetup.isDirty = true;
		}
	}

	DisplayLoadingPromptWindow();
	DisplayLoadingBarPromptWidget();
}

void buildTitleBar() {
	bool addRef = false;
	if (ImGui::BeginMainMenuBar())
	{
		if (ImGui::BeginMenu("File"))
		{
			ShowMenuFile();
			ImGui::EndMenu();
		}
		if (ImGui::MenuItem("Search", "CTRL+F", imGuiWindowInfo.showSearch, true)) {
			imGuiWindowInfo.showSearch = !imGuiWindowInfo.showSearch;
		}
		if (ImGui::BeginMenu("Bundles"))
		{
			if (ImGui::BeginMenu("Streamed", fileType == STREAMEDBUNDLE))
			{
				if (ImGui::MenuItem("Add Reference", NULL)) { imGuiWindowInfo.addRefToStreamed = !imGuiWindowInfo.addRefToStreamed; }
				if (ImGui::MenuItem("Remove Reference", NULL)) {}
				ImGui::EndMenu();
			}
			if (ImGui::BeginMenu("V0036", fileType == BUNDLEV36))
			{
				if (ImGui::MenuItem("Add File", NULL)) { imGuiWindowInfo.addFileToBundle = !imGuiWindowInfo.addFileToBundle; }

				if (ImGui::MenuItem("Test Recompilation", NULL, false)) {
					std::thread(&TestBundleRecompilation).detach();
				}
				ImGui::EndMenu();
			}
			ImGui::EndMenu();
		}
		if (ImGui::BeginMenu("Tools"))
		{
			if (ImGui::MenuItem("Loctext Editor", NULL, getLoctextWindowParams()->showLoctextEditor)) {
				getLoctextWindowParams()->showLoctextEditor = !getLoctextWindowParams()->showLoctextEditor;
			}
			if (ImGui::MenuItem("Script Editor", NULL, GetScriptEditorWindowParameters()->showScriptEditor)) {
				GetScriptEditorWindowParameters()->showScriptEditor = !GetScriptEditorWindowParameters()->showScriptEditor;
			}
			if (ImGui::MenuItem("Marker Editor", NULL, GetMarkerEditorWindowParameters()->showMarkerEditor)) {
				GetMarkerEditorWindowParameters()->showMarkerEditor = !GetMarkerEditorWindowParameters()->showMarkerEditor;
			}
			ImGui::Separator();
			if (ImGui::BeginMenu("Nuts & Bolts")) {
				// Save Editor
				if (ImGui::MenuItem("Save Editor", NULL, imGuiWindowInfo.showSaveEditor)) {
					imGuiWindowInfo.showSaveEditor = !imGuiWindowInfo.showSaveEditor;
				}
				// Vehicle Editor
				if (ImGui::MenuItem("Vehicle Editor", NULL, GetVehicleEditorWindowParameters()->showVehicleEditor)) {
					GetVehicleEditorWindowParameters()->showVehicleEditor = !GetVehicleEditorWindowParameters()->showVehicleEditor;
				}
				ImGui::EndMenu();
			}
			ImGui::EndMenu(); 
		}
		if (ImGui::BeginMenu("ImGui Debug Options"))
		{
			if (ImGui::MenuItem("Show Demo Menu", NULL, imGuiWindowInfo.db_ShowImGuiDemo)) {
				imGuiWindowInfo.db_ShowImGuiDemo = !imGuiWindowInfo.db_ShowImGuiDemo;
			}

			if (ImGui::MenuItem("Show Metrics", NULL, imGuiWindowInfo.db_showMetrics)) {
				imGuiWindowInfo.db_showMetrics = !imGuiWindowInfo.db_showMetrics;
			}
			ImGui::EndMenu();
		}

		imGuiWindowInfo.titleBarHeight = ImGui::GetWindowHeight();

		ImGui::EndMainMenuBar();
	}
}

static void ShowSearchMenu() {
	if (ImGui::Begin("Search", &imGuiWindowInfo.showSearch, ImGuiWindowFlags_NoCollapse)) {
		ImGui::PushID("searchStr");
		ImGui::Text("Find what: ");
		ImGui::SameLine();
		ImGui::InputText("##xx", imGuiWindowInfo.search, 128);
		ImGui::PopID();

		ImGui::PushID("searchAid");
		ImGui::Text("Find via aid: ");
		ImGui::SameLine();
		ImGui::InputScalar("##xx", ImGuiDataType_U32, &imGuiWindowInfo.aidSearch, 0, 0, "%08x", ImGuiInputTextFlags_ParseEmptyRefVal);
		ImGui::PopID();
		ImGui::End();
	}
}

static void ShowBundleComparisonMenu() {
	if (ImGui::Begin("Bundle Comparison", NULL, ImGuiWindowFlags_NoCollapse)) {
		ImGui::PushID("searchStr");
		ImGui::Text("Find what: ");
		ImGui::SameLine();
		ImGui::InputText("##xx", imGuiWindowInfo.search, 128);
		ImGui::PopID();

		ImGui::PushID("searchAid");
		ImGui::Text("Find via aid: ");
		ImGui::SameLine();
		ImGui::InputScalar("##xx", ImGuiDataType_U32, &imGuiWindowInfo.aidSearch, 0, 0, "%08x");
		ImGui::PopID();
		ImGui::End();
	}
}

static void ShowMenuFile()
{
	ImGui::MenuItem("File", NULL, false, false);
	
	if (ImGui::BeginMenu("New")) {
		ImGui::SeparatorText("Main");
		// R1 Bundle Files
		if (ImGui::MenuItem("V36 Bundle File", NULL)) { bundleFile.CreateNewBundleV36(); fileType = BUNDLEV36; }
		if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The V0036 bundle format."); }

		// Ghoulies Bundle Files
		if (ImGui::BeginMenu("Ghoulies Files")) {
			if (ImGui::MenuItem("Bundle", NULL)) { }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The bundle format used by Grabbed by the Ghoulies."); }

			if (ImGui::MenuItem("Demand", NULL)) { }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The immediate on-demand format used by Grabbed by the Ghoulies for various assets."); }
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Pinata Files")) {
			if (ImGui::MenuItem("DB Files", NULL)) { }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The debug package files for Viva Pinata (db_index.txt, debug_hash.bin & debug_pack.bin).\nThese are typically located in \"\\Beta\\debug\\\" or \"\\Beta\\packed\\\"."); }

			if (ImGui::MenuItem("PKG File", NULL)) { }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The general package file format for Viva Pinata."); }
			ImGui::EndMenu();
		}
		ImGui::EndMenu();
	}

	if (ImGui::MenuItem("Open File", "Ctrl+O")) { openFilePrompt(); }
	if (ImGui::IsItemHovered()) { ImGui::SetTooltip("Opens a supported file."); }

	if (ImGui::BeginMenu("Open File (Specific)")) {
		ImGui::SeparatorText("Main");
		// R1 Bundle Files
		if (ImGui::MenuItem("R1 Bundle File", NULL)) { openR1Bundle(); }
		if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The bundle format found in many games using R1 components.\nKnown versions are: V0026, V0031, V0036, V0040."); }

		if (ImGui::MenuItem("Streamed Bundle File", NULL)) { openStreamedBundle(); }
		if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The streamed bundle format.\nSupported ones are: Kameo: Elements of Power, Banjo-Kazooie: Nuts & Bolts, Kinect Sports."); }

		// Ghoulies Bundle Files
		if (ImGui::BeginMenu("Ghoulies Files")) {
			if (ImGui::MenuItem("Bundle", NULL)) { openGhouliesBundle(); }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The bundle format used by Grabbed by the Ghoulies."); }

			if (ImGui::MenuItem("Demand", NULL)) { openGhouliesDemand(); }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The immediate on-demand format used by Grabbed by the Ghoulies for various assets."); }
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Pinata Files")) {
			if (ImGui::MenuItem("DB Files", NULL)) { openPinataDbBundle(); }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The debug package files for Viva Pinata (db_index.txt, debug_hash.bin & debug_pack.bin).\nThese are typically located in \"\\Beta\\debug\\\" or \"\\Beta\\packed\\\"."); }

			if (ImGui::MenuItem("PKG File", NULL)) { openPinataPKGBundle(); }
			if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The general package file format for Viva Pinata."); }
			ImGui::EndMenu();
		}

		// Misc Files
		ImGui::SeparatorText("Misc.");

		if (ImGui::MenuItem("Rare Package File", NULL)) { openRareRPKFile(); }
		if (ImGui::IsItemHovered()) { ImGui::SetTooltip("The package file format used by Rare Replay."); }
		ImGui::EndMenu();
	}
	
	if (ImGui::MenuItem("Open Folder", "Ctrl+Shift+O")) { readFolderGroup(); }
	if (ImGui::IsItemHovered()) { ImGui::SetTooltip("Selects a full folder."); }

	if (ImGui::MenuItem("Save", "Ctrl+S", false, fileType != NONE && strlen(currentFileName) != 0))
	{ 
		std::thread(handleSavingAsync, currentFileName).detach();
	}
	if (ImGui::MenuItem("Save As..", NULL, false, fileType != NONE)) {
		nfdchar_t* saveFile = new char[MAX_PATH];

		nfdchar_t filename[256];
		memset(filename, 0, 256);
		char* end = strrchr(currentFileName, '\\');
		int32_t strLen = strlen(currentFileName);
		int32_t remainLeft = strLen - (end - currentFileName);
		
		if (strlen(currentFileName) != 0) {
			strncpy(filename, end + 1, remainLeft);
		}

		if (NFD_SaveDialog(&saveFile, NULL, 0, NULL, filename) == NFD_OKAY) {
			memset(currentFileName, 0, MAX_PATH);
			strcpy(currentFileName, saveFile);

			std::thread(handleSavingAsync, currentFileName).detach();
		}
		else {
		}
	}
	if (ImGui::MenuItem("Close", NULL, false, fileType != NONE)) { disposeAndCloseActiveFile(); }

	ImGui::Separator();
	if (ImGui::BeginMenu("Export Contents as...", fileType != NONE)) {
		if (ImGui::MenuItem("Raw", NULL, false, fileType != NONE)) {
			int32_t numOfFiles = 0;
			if (fileType == BUNDLEV36) {
				numOfFiles = bundleFile.V36Bundle->header.numSections;
			}
			if (fileType == BUNDLEV31) {
				numOfFiles = bundleFile.V31Bundle->header.numAssets;
			}
			if (fileType == BUNDLEV26) {
				numOfFiles = bundleFile.V26Bundle->header.numOfFiles;
			}
			if (fileType == STREAMEDBUNDLE) {
				numOfFiles = streamBundleFile.header.numEntries;
			}
			if (fileType == GHOUL_BUNDLE) {
				numOfFiles = ghoulBundleFile.entryCount;
			}
			if (fileType == GHOUL_DEMAND) {
				numOfFiles = ghoulDemandFile.gpuList.entryCount;
			}

			SetupLoadingPromptWidget("Waiting for the Pick Folder window...");
			std::thread(exportFilesFromBundleRaw, numOfFiles).detach();
		}
		if (ImGui::MenuItem("Special", NULL, false, fileType == BUNDLEV36)) {
			SetupLoadingPromptWidget("Waiting for the Pick Folder window...");
			std::thread(exportFilesFromBundleSpecial, bundleFile.V36Bundle->header.numSections).detach();
		}
		ImGui::EndMenu();
	}
	ImGui::Separator();

	if (ImGui::MenuItem("Quit", "Alt+F4")) { glfwSetWindowShouldClose(window, 1); }
}

void handleKeyboardShortcuts() {
	// File Shortcuts
	if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_O, ImGuiInputFlags_RouteGlobal)) { openFilePrompt(); }
	if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_O, ImGuiInputFlags_RouteGlobal)) { readFolderGroup(); }
	if (fileType != NONE && strlen(currentFileName) != 0 && ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_S, ImGuiInputFlags_RouteGlobal))
	{
		std::thread(handleSavingAsync, currentFileName).detach();
	}
}

void exportFilesFromBundleRaw(int fileCount) {
	char* outPath;

	if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
		CloseLoadingPromptWidget();
		SetupLoadingBarPromptWidget("Currently exporting the raw content...", fileCount);
		char lbl[1024];
		char type[32];

		if (fileType == BUNDLEV36) {
			for (int32_t i = 0; i < bundleFile.V36Bundle->header.numSections; i++) {
				int32_t fileId = bundleFile.V36Bundle->sectionTable.fileInfos[i].asset - 1;
				int32_t sectId = bundleFile.V36Bundle->sectionTable.fileInfos[i].sectionType - 1;

				memset(lbl, 0, 1024);
				memset(type, 0, 32);

				// Check if the entry label we're reading contains "aid_".
				char* ptr = strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileId], "aid_");
				if (ptr != NULL) {
					// If so, copy the contents from the location of that and fetch the asset type.
					strcpy(lbl, ptr);

					assetGetTypeFromString(lbl + 4, type);
				}
				else {
					// Else, just copy the contents of the label to the dest.
					strcpy(lbl, bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileId]);
				}

				//All (properly named) texture files end with "\default.rtx". Filter that out as well.
				if (strcmp(type, "texture") == 0) {
					strtok(lbl, "\\");
				}

				char* buf = (char*)malloc(1024);

				sprintf(buf, "%s\\%s%s", outPath, lbl, bundleFile.V36Bundle->sectionTable.sectionLabels[sectId]);

				FILE* writeFile = fopen(buf, "wb");

				if (writeFile == NULL) {
					ASSERT("An error occured while creating the output file (%s).\n", buf);
					return;
				}

				char* data = bundleFile.V36Bundle->getFileData(i);

				size_t written = fwrite(data, sizeof(char), bundleFile.V36Bundle->sectionTable.fileInfos[i].size, writeFile);

				if (written != bundleFile.V36Bundle->sectionTable.fileInfos[i].size) {
					ASSERT("An error occured while writing data to output file.\n");
				}

				int32_t flush = fflush(writeFile);

				if (flush != 0) {
					ASSERT("An error occured while flushing data to output file.\n");
				}

				fclose(writeFile);

				free((void*)buf);
				free(data);

				IncreaseCurrentSavedOnLoadingWidget();
			}
		}
		if (fileType == STREAMEDBUNDLE) {
			for (int32_t i = 0; i < streamBundleFile.header.numEntries; i++) {
				memset(lbl, 0, 1024);
				memset(type, 0, 32);

				char* buf = (char*)malloc(1024);

				char* data = streamBundleFile.getFileData(i);

				if (streamBundleFile.bundleFiles[i].entryType == ENTRY_BUNDLE) {
					// Check if the entry label we're reading contains "aid_".
					char* ptr = nullptr;
					if (streamBundleFile.header.version == STREAMBUNDLE_NOVVERSION) {
						ptr = strstr(streamBundleFile.bundleFiles[i].bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[0], "aid_");
					}
					if (streamBundleFile.header.version == STREAMBUNDLE_SEPTVERSION) {
						ptr = strstr(streamBundleFile.bundleFiles[i].bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[0], "aid_");
					}

					if (ptr != NULL) {
						// If so, copy the contents from the location of that and fetch the asset type.
						strcpy(lbl, ptr);

						assetGetTypeFromString(lbl + 4, type);
					}
					else {
						// Else, just copy the contents of the label to the dest.
						if (streamBundleFile.header.version == STREAMBUNDLE_NOVVERSION) {
							strcpy(lbl, streamBundleFile.bundleFiles[i].bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[0]);
						}
						if (streamBundleFile.header.version == STREAMBUNDLE_SEPTVERSION) {
							strcpy(lbl, streamBundleFile.bundleFiles[i].bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[0]);
						}
					}

					//All (properly named) texture files end with "\default.rtx". Filter that out as well.
					if (strcmp(type, "texture") == 0) {
						strtok(lbl, "\\");
					}

					sprintf(buf, "%s\\%s.bnl", outPath, lbl);
				}
				if (streamBundleFile.bundleFiles[i].entryType == ENTRY_DNBW) {
					sprintf(buf, "%s\\aid_xwavebank_banjox_%s.xwb", outPath, streamBundleFile.bundleFiles[i].waveBankFile.bankName);
				}

				FILE* writeFile = fopen(buf, "wb");

				if (writeFile == NULL) {
					ASSERT("An error occured while creating the output file (%s).\n", buf);
					return;
				}

				size_t written = fwrite(data, sizeof(char), streamBundleFile.fileEntries[i].assetSize, writeFile);

				if (written != streamBundleFile.fileEntries[i].assetSize) {
					ASSERT("An error occured while writing data to output file.\n");
				}

				int32_t flush = fflush(writeFile);

				if (flush != 0) {
					ASSERT("An error occured while flushing data to output file.\n");
				}

				fclose(writeFile);

				free((void*)buf);
				free(data);

				IncreaseCurrentSavedOnLoadingWidget();
			}
		}
		if (fileType == BUNDLEV31) {
			for (int32_t i = 0; i < bundleFile.V31Bundle->header.numAssets; i++) {
				memset(lbl, 0, 1024);
				memset(type, 0, 32);

				// Check if the entry label we're reading contains "aid_".
				char* ptr = strrchr(bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i], '\\');
				if (ptr != NULL) {
					strcpy(lbl, ptr);
				}
				else {
					// Else, just copy the contents of the label to the dest.
					strcpy(lbl, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i]);
				}

				char* buf = (char*)malloc(2048);
				sprintf(buf, "%s", outPath);

				if (strstr(bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i], "UberRoot") != nullptr) {
					char* charBuffer = (char*)malloc(2048);
					strcpy(charBuffer, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i] + 0x1A);

					size_t tokCount = strlen(charBuffer);

					if (strstr(bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i], "XENONBETA_v1") != nullptr) {
						tokCount -= strlen("XENONBETA_v1\\");
					}

					char* tok = strtok(charBuffer, "\\");

					int32_t curLen = 0;
					while (curLen < tokCount - strlen(lbl)) {
						strcat(buf, "\\");
						strcat(buf, tok);
						std::filesystem::create_directory(buf);

						PRINT("%s\n", tok);

						tok = strtok(NULL, "\\");

						PRINT("%d - %d\n", curLen, tokCount);
						curLen += strcspn(bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i] + 0x1A + curLen, "\\") + 1;
					}

					free(charBuffer);
				}

				strcat(buf, "\\");
				strcat(buf, lbl);

				FILE* writeFile = fopen(buf, "wb");

				if (writeFile == NULL) {
					ASSERT("An error occured while creating the output file (%s).\n", buf);
					return;
				}

				PRINT("Exporting %s.\n", buf);

				for (int32_t s = 0; s < bundleFile.V31Bundle->header.numSectionTypes; s++) {
					int32_t fileInfoIDX = bundleFile.V31Bundle->GetMatchingFileInfoIdx(i + 1, s + 1);
					if (fileInfoIDX == -1) break;

					char* data = bundleFile.V31Bundle->getFileData(fileInfoIDX);

					size_t written = fwrite(data, sizeof(char), bundleFile.V31Bundle->fileInfoTable.fileInfoEntries[fileInfoIDX].size, writeFile);

					if (written != bundleFile.V31Bundle->fileInfoTable.fileInfoEntries[fileInfoIDX].size) {
						ASSERT("An error occured while writing data to output file.\n");
					}

					free(data);
				}

				int32_t flush = fflush(writeFile);

				if (flush != 0) {
					ASSERT("An error occured while flushing data to output file.\n");
				}

				fclose(writeFile);

				free((void*)buf);

				IncreaseCurrentSavedOnLoadingWidget();
			}
		}
		if (fileType == GHOUL_BUNDLE) {
			for (int i = 0; i < ghoulBundleFile.entryCount; i++) {
				char* dataOut = (char*)malloc(2048);
				sprintf(dataOut, "%s\\%s.data", outPath, ghoulBundleFile.fileEntries[i].fileName);

				FILE* writeFile = fopen(dataOut, "wb");

				if (writeFile == NULL) {
					ASSERT("An error occured while creating the output file (%s).\n", dataOut);
					return;
				}

				PRINT("Exporting %s.\n", dataOut);

				char* data = ghoulBundleFile.GetFileData(i);
				size_t written = fwrite(data, 1, ghoulBundleFile.fileEntries[i].dataSectSize, writeFile);

				if (written != ghoulBundleFile.fileEntries[i].dataSectSize) {
					ASSERT("An error occured while writing data to output file.\n");
				}

				int32_t flush = fflush(writeFile);

				if (flush != 0) {
					ASSERT("An error occured while flushing data to output file.\n");
				}

				fclose(writeFile);

				free((void*)data);
				free((void*)dataOut);

				for (int32_t k = 0; k < ghoulBundleFile.gpuList[i].entryCount; k++) {
					char* gpuOut = (char*)malloc(2048);
					sprintf(gpuOut, "%s\\%s.gpu(%d)", outPath, ghoulBundleFile.fileEntries[i].fileName, k + 1);

					writeFile = fopen(gpuOut, "wb");

					if (writeFile == NULL) {
						ASSERT("An error occured while creating the output file (%s).\n", gpuOut);
						return;
					}

					PRINT("Exporting %s.\n", gpuOut);

					char* gpuData = ghoulBundleFile.GetFileGPU(i, k);

					written = fwrite(gpuData, sizeof(char), ghoulBundleFile.gpuList[i].offsets[k].size, writeFile);

					if (written != ghoulBundleFile.gpuList[i].offsets[k].size) {
						ASSERT("An error occured while writing data to output file.\n");
					}

					flush = fflush(writeFile);

					if (flush != 0) {
						ASSERT("An error occured while flushing data to output file.\n");
					}

					fclose(writeFile);

					free(gpuData);
					free(gpuOut);
				}
				IncreaseCurrentSavedOnLoadingWidget();
			}
		}
		if (fileType == GHOUL_DEMAND) {
			char* dataOut = (char*)malloc(2048);
			sprintf(dataOut, "%s\\export.data", outPath);

			FILE* writeFile = fopen(dataOut, "wb");

			if (writeFile == NULL) {
				ASSERT("An error occured while creating the output file (%s).\n", dataOut);
				return;
			}

			PRINT("Exporting %s.\n", dataOut);

			char* data = ghoulDemandFile.GetDataSection();
			size_t written = fwrite(data, 1, ghoulDemandFile.dataSectSize, writeFile);

			if (written != ghoulDemandFile.dataSectSize) {
				ASSERT("An error occured while writing data to output file.\n");
			}

			int32_t flush = fflush(writeFile);

			if (flush != 0) {
				ASSERT("An error occured while flushing data to output file.\n");
			}

			fclose(writeFile);

			free((void*)data);
			free((void*)dataOut);

			for (int32_t i = 0; i < ghoulDemandFile.gpuList.entryCount; i++) {
				char* gpuOut = (char*)malloc(2048);
				sprintf(gpuOut, "%s\\export.gpu(%d)", outPath, i + 1);

				writeFile = fopen(gpuOut, "wb");

				if (writeFile == NULL) {
					ASSERT("An error occured while creating the output file (%s).\n", gpuOut);
					return;
				}

				PRINT("Exporting %s.\n", gpuOut);

				char* gpuData = ghoulDemandFile.GetGpuSection(i);

				written = fwrite(gpuData, sizeof(char), ghoulDemandFile.gpuList.entries[i].size, writeFile);

				if (written != ghoulDemandFile.gpuList.entries[i].size) {
					ASSERT("An error occured while writing data to output file.\n");
				}

				flush = fflush(writeFile);

				if (flush != 0) {
					ASSERT("An error occured while flushing data to output file.\n");
				}

				fclose(writeFile);

				free(gpuData);
				free(gpuOut);

				IncreaseCurrentSavedOnLoadingWidget();
			}
		}

		CloseLoadingBarPromptWidget();
	}
	CloseLoadingPromptWidget();
}

void exportFilesFromBundleSpecial(int fileCount) {
	char* outPath;

	if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
		CloseLoadingPromptWidget();
		SetupLoadingBarPromptWidget("Currently exporting the file contents...", fileCount);
		char lbl[1024];
		char type[32];

		if (fileType == BUNDLEV36) {
			for (int32_t i = 0; i < bundleFile.V36Bundle->header.numSections; i++) {
				int32_t fileId = bundleFile.V36Bundle->sectionTable.fileInfos[i].asset - 1;
				int32_t sectId = bundleFile.V36Bundle->sectionTable.fileInfos[i].sectionType - 1;

				memset(lbl, 0, 1024);
				memset(type, 0, 32);

				// Check if the entry label we're reading contains "aid_".
				char* ptr = strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileId], "aid_");
				if (ptr != NULL) {
					// If so, copy the contents from the location of that and fetch the asset type.
					strcpy(lbl, ptr);

					assetGetTypeFromString(lbl + 4, type);
				}
				else {
					// Else, just copy the contents of the label to the dest.
					strcpy(lbl, bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileId]);
				}

				// All (properly named) texture files end with "\default.rtx". Filter that out as well.
				if (strcmp(type, "texture") == 0) {
					strtok(lbl, "\\");
				}

				char* buf = (char*)malloc(1024);

				int32_t typeId = GetAssetIDFromType(type);
				switch (typeId) {
				case 0x11:
					sprintf(buf, "%s\\%s.ini", outPath, lbl);
					break;
				default:
					sprintf(buf, "%s\\%s%s", outPath, lbl, bundleFile.V36Bundle->sectionTable.sectionLabels[sectId].label);
					break;
				}

				char* data = bundleFile.V36Bundle->getFileData(i);

				switch (typeId) {
				case 0x11:
					{
						LoctextFile* tempLoc = new LoctextFile();
						tempLoc->ParseLoctextData(data);

						tempLoc->ExportToFileRaw(buf);

						delete(tempLoc);
						break;
					}
				default:
					{
						free(data);
					}
				}

				free((void*)buf);
				IncreaseCurrentSavedOnLoadingWidget();
			}
		}
		else if (fileType == STREAMEDBUNDLE) {
		}

		CloseLoadingBarPromptWidget();
	}
	CloseLoadingPromptWidget();
}

static void openFilePrompt() {
	nfdchar_t* outPath = NULL;

	if (NFD_OpenDialogU8(&outPath, NULL, 0, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);

		PRINT("File picked: %s\n", currentFileName);

		DetermineAndLoadFileType(currentFileName);
	}
	else {
	}
}

static void openR1Bundle() {
	nfdchar_t* outPath = NULL;

	if (NFD_OpenDialogU8(&outPath, NULL, 0, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);

		PRINT("File picked: %s\n", currentFileName);

		// Note: DON'T FORGET TO DETACH THE LOAD THREAD. IT CAUSES ISSUES IF YOU DON'T (SUCH AS CRASHING).
		std::thread(&readCaffFile).detach();
	}
	else {
	}
}

static void openStreamedBundle() {
	nfdchar_t* outPath = NULL;

	if (NFD_OpenDialogU8(&outPath, NULL, 0, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);

		PRINT("File picked: %s\n", currentFileName);

		// Note: DON'T FORGET TO DETACH THE LOAD THREAD. IT CAUSES ISSUES IF YOU DON'T (SUCH AS CRASHING).
		std::thread(&readOtherSupportedFile, SupportedFileType::STREAMEDBUNDLE).detach();
	}
	else {
	}
}

static void openPinataDbBundle() {
	nfdchar_t* outPath = NULL;

	if (NFD_PickFolderU8(&outPath, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);
		PRINT("Folder picked: %s\n", currentFileName);

		strcpy(imGuiWindowInfo.saveData.loadingMessage, "Currently loading Viva Pinata DB Files...");
		imGuiWindowInfo.saveData.targetType = PINATA_DBBUNDLE;
		//imGuiWindowInfo.saveData.loadThread = std::thread(&DBBundle::readStandaloneDbBundleFiles, PinataDbBundleFile, currentFileName);
		//imGuiWindowInfo.saveData.loadThread.detach();
		std::thread(&readOtherSupportedFile, SupportedFileType::PINATA_DBBUNDLE).detach();
	}
	else {
	}
}

static void openPinataPKGBundle() {
	nfdchar_t* outPath = NULL;
	nfdu8filteritem_t filters[1] = { { "PKG File", "pkg" } };

	if (NFD_OpenDialogU8(&outPath, filters, 1, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);
		PRINT("File picked: %s\n", currentFileName);

		strcpy(imGuiWindowInfo.saveData.loadingMessage, "Currently loading Viva Pinata PKG File...");
		imGuiWindowInfo.saveData.targetType = PINATA_PKG;
		//imGuiWindowInfo.saveData.loadThread = std::thread(&DBBundle::readStandaloneDbBundleFiles, PinataDbBundleFile, currentFileName);
		//imGuiWindowInfo.saveData.loadThread.detach();
		std::thread(&readOtherSupportedFile, SupportedFileType::PINATA_PKG).detach();
	}
	else {
	}
}

static void openGhouliesBundle() {
	nfdchar_t* outPath = NULL;

	if (NFD_OpenDialogU8(&outPath, NULL, 0, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);
		PRINT("File picked: %s\n", currentFileName);

		imGuiWindowInfo.saveData.targetType = GHOUL_BUNDLE;
		std::thread(&readOtherSupportedFile, SupportedFileType::GHOUL_BUNDLE).detach();
	}
	else {
	}
}

static void openGhouliesDemand() {
	nfdchar_t* outPath = NULL;

	if (NFD_OpenDialogU8(&outPath, NULL, 0, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);
		PRINT("File picked: %s\n", currentFileName);

		imGuiWindowInfo.saveData.targetType = GHOUL_DEMAND;
		std::thread(&readOtherSupportedFile, SupportedFileType::GHOUL_DEMAND).detach();
	}
	else {
	}
}

static void openRareRPKFile() {
	nfdchar_t* outPath = NULL;
	nfdu8filteritem_t filters[1] = { { "RPK File", "rpk,rpk.gz" } };

	if (NFD_OpenDialogU8(&outPath, filters, 1, "") == NFD_OKAY) {

		if (fileType != NONE) {
			disposeAndCloseActiveFile();
		}

		SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);

		sprintf(currentFileName, "%s", outPath);
		PRINT("File picked: %s\n", currentFileName);

		//imGuiWindowInfo.saveData.targetType = RR_RPK;
		std::thread(&readOtherSupportedFile, SupportedFileType::RR_RPK).detach();
	}
	else {
	}
}

void readFolderGroup()
{
	nfdchar_t* outPath = NULL;

	if (NFD_PickFolderU8(&outPath, "") == NFD_OKAY) {
		SetupLoadingPromptWidget("Currently reading the folder. Please wait.");
		std::thread(&readFolderLogicGroup, outPath).detach();
	}
	else {
	}
}

void readFolderLogicGroup(char* outPath)
{
	if (fileType != NONE) {
		disposeAndCloseActiveFile();
	}

	sprintf(currentFileName, "%s", outPath);
	PRINT("Folder picked: %s\n", currentFileName);

	folderFile.currentDirectory = (char*)malloc(MAX_PATH);
	sprintf(folderFile.currentDirectory, "%s", outPath);

	for (auto& entry : std::filesystem::recursive_directory_iterator(outPath))
	{
		if (entry.is_regular_file())
		{
			char* recFileName = (char*)malloc(MAX_PATH);
			memset(recFileName, 0, MAX_PATH);
			wcstombs(recFileName, entry.path().c_str() + strlen(outPath) + 1, MAX_PATH);
			PRINT("File Found: %s\n", recFileName);

			char* recFilePath = (char*)malloc(MAX_PATH);
			memset(recFilePath, 0, MAX_PATH);
			wcstombs(recFilePath, entry.path().c_str(), MAX_PATH);


			folderFile.fileCount++;
			folderFile.fileNames.push_back(recFileName);

			int type = DetermineFileType(recFilePath);

			folderFile.fileTypes.push_back((SupportedFileType)type);
		}
	}

	isTimerCounting = false;
	CloseLoadingPromptWidget();

	fileType = FOLDER_GROUP;
}

/// <summary>
/// Constructs the Filelist, File Info and Properties windows.
/// </summary>
void buildMainWindow() {

	displayAvailableFilesList(imGuiWindowInfo.titleBarHeight);
	displayFileInfo(imGuiWindowInfo.titleBarHeight);
	displayProperties(imGuiWindowInfo.titleBarHeight);
}

#pragma region File Info
void displayFileInfo(float barHeight) {
	int32_t width;
	int32_t height;
	glfwGetWindowSize(window, &width, &height);
	ImGui::SetNextWindowPos(ImVec2(0, barHeight));
	ImGui::SetNextWindowSize(ImVec2(width / 2.5, (height / 2) - barHeight));

	if (ImGui::Begin("Bundle File", 0, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus)) {
		SupportedFileType currentType = fileType;
		if (folderFile.currentType != NONE) currentType = folderFile.currentType;
		switch (currentType)
		{
		case NONE:
			ImGui::Text("No File Present.");
			break;
		case BUNDLEV40:
			displayBundleV40Info();
			break;
		case BUNDLEV36:
			displayBundleV36Info();
			break;
		case BUNDLEV31:
			displayBundleV31Info();
			break;
		case STREAMEDBUNDLE:
			displayStreamBundleInfo();
			break;
		case GHOUL_BUNDLE:
			displayGhoulBundleInfo();
			break;
		case GHOUL_DEMAND:
			displayGhoulDemandInfo();
			break;
		case PINATA_DBBUNDLE:
			displayPinataDbFileInfo();
			break;
		case PINATA_PKG:
			displayPinataPkgInfo();
			break;
		case RR_RPK:
			displayRPKInfo();
			break;
		}
		ImGui::End();
	}
}

void displayBundleV36Info() {
	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		if (strlen(currentFileName) != 0)
		{
			strncpy(filename, end + 1, remainLeft);
			ImGui::Text("Filename: %s", filename);
		}
		ImGui::SeparatorText("Bundle Information");
		ImGui::Text("Bundle Version: %s", bundleFile.V36Bundle->header.versionString);
		ImGui::Text("Bundle CRC: %08x", bundleFile.V36Bundle->header.headerHash);
		if (activeManifest != nullptr) {
			ImGui::Text("Timestamp: %08x -> %s", activeManifest->timestamp, ctime(&activeManifest->timestamp));
		}

		if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
			ImGui::BeginDisabled();
		}
		bool comp = bundleFile.V36Bundle->header.compression;
		ImGui::Checkbox("Compressed", &comp);
		bundleFile.V36Bundle->header.compression = comp;
		
		bool byteSwap = bundleFile.V36Bundle->header.byteswapFlags;
		ImGui::Checkbox("Byteswapped", &byteSwap);
		bundleFile.V36Bundle->header.byteswapFlags = byteSwap;
		if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
			ImGui::EndDisabled();
		}
		ImGui::Text("Total Unique Assets / Total Asset Entries - %d / %d", bundleFile.V36Bundle->header.numAssets, bundleFile.V36Bundle->header.numSections);
		ImGui::Text("Total Byteswaps / Total Byteswap Groups - %d / %d", bundleFile.V36Bundle->header.numByteswaps, bundleFile.V36Bundle->header.numByteswapGroups);
		ImGui::Text("Total Relocations / Total Relocation Groups - %d / %d", bundleFile.V36Bundle->header.numRelocations, bundleFile.V36Bundle->header.numRelocationGroups);
		ImGui::Text("Total Mapped Byteswaps / Total Mapped Byteswaps Groups - %d / %d", bundleFile.V36Bundle->header.numMappedByteswaps, bundleFile.V36Bundle->header.numMappedByteswapGroups);
		ImGui::Text("Total Mapped Relocations / Total Mapped Relocation Groups - %d / %d", bundleFile.V36Bundle->header.numMappedRelocations, bundleFile.V36Bundle->header.numMappedRelocationGroups);
		ImGui::Text("Total Pool Items: %d", bundleFile.V36Bundle->header.numPoolItems);

		ImGui::Spacing();
		ImGui::SeparatorText("Bundle Sections");
		if (bundleFile.V36Bundle->header.sectTable.compressedSize == bundleFile.V36Bundle->header.sectTable.size) {
			ImGui::Text("Section Table - Total Size: %d", bundleFile.V36Bundle->header.sectTable.size);
		}
		else {
			ImGui::Text("Section Table - Uncomped/Comped Sizes: %d/%d", bundleFile.V36Bundle->header.sectTable.size, bundleFile.V36Bundle->header.sectTable.compressedSize);
		}

		if (bundleFile.V36Bundle->header.relocTable.compressedSize == bundleFile.V36Bundle->header.relocTable.size) {
			ImGui::Text("File Table - Total Size: %d", bundleFile.V36Bundle->header.relocTable.size);
		}
		else {
			ImGui::Text("File Table - Uncomped/Comped Size: %d", bundleFile.V36Bundle->header.relocTable.size, bundleFile.V36Bundle->header.relocTable.compressedSize);
		}
		
		ImGui::Spacing();
		ImGui::Text("Available Section(s): {");
		for (int32_t i = 0; i < bundleFile.V36Bundle->header.numSectionTypes; i++) {
			ImGui::Text("     %s", bundleFile.V36Bundle->sectionTable.sectionLabels[i].label);
		}
		ImGui::Text("}");
	}
	catch (std::exception e) {
		PRINT("%s\n", e.what());
	}
}

void displayBundleV40Info() {
	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("Bundle Information");
		ImGui::Text("Bundle Version: %s", bundleFile.V40Bundle->header.versionString);
		ImGui::Text("Bundle CRC: %08x", bundleFile.V40Bundle->header.headerHash);
		time_t time = bundleFile.V40Bundle->header.timestamp;
		ImGui::Text("Timestamp: %08x -> %s", bundleFile.V40Bundle->header.timestamp, ctime(&time));
		bool val = bundleFile.V40Bundle->header.compression;
		ImGui::Checkbox("Compressed", &val);
		//ImGui::Text("Bundle Compression Status: %s", (bundleFile.V36Bundle->header.compression == 1 ? "Compressed" : "Uncompressed"));
		ImGui::Spacing();
		ImGui::SeparatorText("Bundle Sections");
		if (bundleFile.V40Bundle->header.sectTable.compressedSize == bundleFile.V40Bundle->header.sectTable.size) {
			ImGui::Text("Section Table - Total Size: %d", bundleFile.V40Bundle->header.sectTable.size);
		}
		else {
			ImGui::Text("Section Table - Uncomped/Comped Sizes: %d/%d", bundleFile.V40Bundle->header.sectTable.size, bundleFile.V40Bundle->header.sectTable.compressedSize);
		}

		if (bundleFile.V40Bundle->header.relocTable.compressedSize == bundleFile.V40Bundle->header.relocTable.size) {
			ImGui::Text("File Table - Total Size: %d", bundleFile.V40Bundle->header.relocTable.size);
		}
		else {
			ImGui::Text("File Table - Uncomped/Comped Size: %d", bundleFile.V40Bundle->header.relocTable.size, bundleFile.V40Bundle->header.relocTable.compressedSize);
		}

		ImGui::Spacing();
		ImGui::Text("Available Section(s): {");
		for (int32_t i = 0; i < bundleFile.V40Bundle->header.numSectionTypes; i++) {
			ImGui::Text("     %s", bundleFile.V40Bundle->sectionTable.sectionLabels[i].label);
		}
		ImGui::Text("}");
	}
	catch (std::exception e) {
		PRINT("%s\n", e.what());
	}
}

void displayBundleV31Info() {
	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("Bundle Information");
		ImGui::Text("Bundle Version: %s", bundleFile.V31Bundle->header.versionString);
		ImGui::Text("Bundle CRC: %08x", bundleFile.V31Bundle->header.headerHash);
		ImGui::Text("Bundle Compression Status: %s", (bundleFile.V31Bundle->header.compression == 1 ? "Compressed" : "Uncompressed"));
		ImGui::Spacing();
		ImGui::SeparatorText("Bundle Sections");
		ImGui::Spacing();
		ImGui::Text("Available Section(s): {");
		for (int32_t i = 0; i < bundleFile.V31Bundle->header.numSectionTypes; i++) {
			ImGui::Text("     %s", bundleFile.V31Bundle->sectionEntries[i].sectionType);
		}
		ImGui::Text("}");
	}
	catch (int32_t e) {
	}
}

void displayStreamBundleInfo() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		ImGui::Text("Currently viewing a contained bundle file...");
		ImGui::Separator();
		const char* version = streamBundleFile.bundleFiles[imGuiWindowInfo.streamBundleSelectedBundle].bundleFile.GetVersionHeader();
		if (strncmp(version, BUNDLEV31_VER, 16) == 0) {
			displayBundleV31Info();
		}
		if (strncmp(version, BUNDLEV36_VER, 16) == 0) {
			displayBundleV36Info();
		}
		if (strncmp(version, BUNDLEV40_VER, 16) == 0) {
			displayBundleV40Info();
		}
		return;
	}

	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("Streamed Bundle Information");
		ImGui::Text("Timestamp: %08x -> %s", streamBundleFile.header.timestamp, ctime(&streamBundleFile.header.timestamp));
		ImGui::Spacing();
		ImGui::SeparatorText("Bundle Sections");
		ImGui::Text("TODO: fill this area.");
		ImGui::Spacing();
		ImGui::Text("References to other streamed bundles: {");
		for (int32_t i = 0; i < streamBundleFile.header.numParents; i++) {
			int32_t slot1 = (streamBundleFile.header.referenceTable[i] >> 24) & 0xFF;
			int32_t slot2 = (streamBundleFile.header.referenceTable[i] >> 16) & 0xFF;
			int32_t slot3 = (streamBundleFile.header.referenceTable[i] >> 8) & 0xFF;
			int32_t slot4 = streamBundleFile.header.referenceTable[i] & 0xFF;

			ImGui::Text("     GAME:\\Bundle\\%02x\\%02x%02x%02x", slot1, slot2, slot3, slot4);
		}
		ImGui::Text("}");
	}
	catch (int32_t e) {
	}
}

void displayGhoulBundleInfo() {
	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("Bundle Information");
		bool isComped = ghoulBundleFile.isCompressed;
		ImGui::Checkbox("Is Compressed", &isComped);
		ghoulBundleFile.isCompressed = isComped;

		ImGui::Spacing();
		ImGui::SeparatorText("Bundle Sections");
		ImGui::Text("Data Section - Offset: %d", ghoulBundleFile.dataSectOffset);
		ImGui::Text("Data Section - Size: %d", ghoulBundleFile.dataSectSize);

		if (ghoulBundleFile.gpuSectOffset != 0) {
			ImGui::Text("GPU Section - Offset: %d", ghoulBundleFile.gpuSectOffset);
			ImGui::Text("GPU Section - Size: %d", ghoulBundleFile.gpuSectSize);
		}
	}
	catch (int32_t e) {
	}
}

void displayGhoulDemandInfo() {
	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("Bundle Information");

		time_t time = ghoulDemandFile.timestamp;

		ImGui::Text("Timestamp: %08x -> %s", ghoulDemandFile.timestamp, ctime(&time));

		ImGui::Spacing();
		ImGui::SeparatorText("Bundle Sections");
		ImGui::Text("Data Section - Offset: %d", ghoulDemandFile.dataSectOffset);
		ImGui::Text("Data Section - Size: %d", ghoulDemandFile.dataSectSize);

		if (ghoulDemandFile.gpuSectOffset != 0) {
			ImGui::Text("GPU Section - Offset: %d", ghoulDemandFile.gpuSectOffset);
			ImGui::Text("GPU Section - Size: %d", ghoulDemandFile.gpuSectSize);
		}
	}
	catch (int32_t e) {
	}
}

void displayPinataDbFileInfo() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		ImGui::Text("Currently viewing a contained bundle file...");
		ImGui::Separator();
		displayBundleV36Info();
		return;
	}

	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("Database Information");
		ImGui::Text("Number of Files: %d", PinataDbBundleFile.indexCount);
	}
	catch (int32_t e) {
	}
}

void displayPinataPkgInfo() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		ImGui::Text("Currently viewing a contained bundle file...");
		ImGui::Separator();
		displayBundleV36Info();
		return;
	}

	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("PKG Information");
		ImGui::Text("Version: %d", PinataPKGFile.header.version);
		ImGui::Text("Number of Files: %d", PinataPKGFile.header.entryCount);
	}
	catch (int32_t e) {
	}
}

void displayRPKInfo() {
	char filename[256];
#if _WIN32
	char* end = strrchr(currentFileName, '\\');
#else
	char* end = strrchr(currentFileName, '/');
#endif
	int32_t strLen = strlen(currentFileName);
	int32_t remainLeft = strLen - (end - currentFileName);

	try {
		strncpy(filename, end + 1, remainLeft);
		ImGui::Text("Filename: %s", filename);
		ImGui::SeparatorText("File Information");

		ImGui::Spacing();
		ImGui::Text("Num. of Files - %d", rpkFile.fileCount);
	}
	catch (int32_t e) {
	}
}
#pragma endregion

#pragma region Properties
void displayProperties(float barHeight) {
	int32_t width;
	int32_t height;
	glfwGetWindowSize(window, &width, &height);
	ImGui::SetNextWindowPos(ImVec2(0, (height / 2)));
	ImGui::SetNextWindowSize(ImVec2(width / 2.5, (height / 2)));

	if (ImGui::Begin("Properties", 0, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_HorizontalScrollbar)) {
		SupportedFileType currentType = fileType;
		if (folderFile.currentType != NONE && fileIdx != -1) currentType = folderFile.currentType;
		if (folderFile.currentType != NONE) {
			if(folderFile.currentType == GHOUL_DEMAND) currentType = folderFile.currentType;
			else if(fileIdx != -1) currentType = folderFile.currentType;
		}

		switch (currentType)
		{
		case BUNDLEV36:
			displayActiveBundleV36Property();
			break;
		case BUNDLEV40:
			displayActiveBundleV40Property();
			break;
		case STREAMEDBUNDLE:
			displayActiveStreamBundleFileProperty();
			break;
		case BUNDLEV31:
			displayActiveBundleV31Property();
			break;
		case BUNDLEV26:
			displayActiveBundleV26Property();
			break;
		case GHOUL_BUNDLE:
			displayActiveGhoulBundleProperty();
			break;
		case GHOUL_DEMAND:
			displayActiveGhoulDemandProperty();
			break;
		case RR_RPK:
			displayActiveRPKFileProperty();
			break;
		case PINATA_DBBUNDLE:
			displayActivePinataDbBundleFileProperty();
			break;
		case PINATA_PKG:
			displayActivePinataPKGFileProperty();
			break;
		}

		ImGui::End();
	}
}

void displaySpecialActionProperty() {
	char lbl[256] = { 0 };
	char type[32] = { 0 };
	char domain[16] = { 0 };

	memset(lbl, 0, 1024);
	memset(type, 0, 32);
	memset(domain, 0, 16);

	SupportedFileType currentType = fileType;
	if (folderFile.currentType != NONE && fileIdx != -1) currentType = folderFile.currentType;
	if (folderFile.currentType != NONE) {
		if (folderFile.currentType == GHOUL_DEMAND) currentType = folderFile.currentType;
		else if (fileIdx != -1) currentType = folderFile.currentType;
	}

	int32_t currentAssetType = assetType;

	switch (currentType)
	{
	case BUNDLEV36: {
		char* ptr = strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], "aid_");
		if (ptr != NULL) {
			strcpy(lbl, ptr);
			assetGetTypeFromString(lbl + 4, type);
			assetGetTypeFromString(lbl + 4 + strlen(type) + 1, domain);
		}
		else {
			ptr = strrchr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], '\\');
			if (ptr != NULL) {
				strcpy(lbl, ptr + 1);
			}
			else {
				strcpy(lbl, bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1]);
			}
		}
	}
		break;
	case BUNDLEV40: {
		char* ptr = strstr(bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], "AMID_");
		if (ptr != NULL) {
			strcpy(lbl, ptr);
			assetGetTypeFromString(lbl + 0x9, type);
		}
		else {
			ptr = strrchr(bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], '\\');
			if (ptr != NULL) {
				strcpy(lbl, ptr + 1);
			}
			else {
				strcpy(lbl, bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1]);
			}
		}
	}
		break;
	case BUNDLEV31: {
		if (bundleFile.V31Bundle->fileInfoTable.debugTable.sizeOfStringTable == 0) return;
		char* ptr = strrchr(bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId], '\\');
		if (ptr != NULL) {
			strcpy(lbl, ptr + 1);
		}
		else {
			strcpy(lbl, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId]);
		}
	}
		break;
	case BUNDLEV26: {
		if (bundleFile.V26Bundle->fileInfoTable.debugTable.sizeOfStringTable == 0) return;
		char* ptr = strrchr(bundleFile.V26Bundle->fileInfoTable.debugTable.fileNames[fileId], '\\');
		if (ptr != NULL) {
			strcpy(lbl, ptr + 1);
		}
		else {
			strcpy(lbl, bundleFile.V26Bundle->fileInfoTable.debugTable.fileNames[fileId]);
		}
	}
		break;
	case GHOUL_BUNDLE: {
		char* ptr = strstr(ghoulBundleFile.fileEntries[fileId].fileName, "aid_");
		if (ptr != NULL) {
			strcpy(lbl, ptr);
			assetGetTypeFromString(lbl + 4, type);
		}
		else {
			strcpy(lbl, ghoulBundleFile.fileEntries[fileId].fileName);
		}
	}
		break;
	case GHOUL_DEMAND:
		displayActiveGhoulDemandProperty();
		break;
	case RR_RPK:
		displayActiveRPKFileProperty();
		break;
	case PINATA_DBBUNDLE:
		displayActivePinataDbBundleFileProperty();
		break;
	case PINATA_PKG:
		displayActivePinataPKGFileProperty();
		break;
	}

	switch (currentAssetType)
	{
	case 0:
		if (ImGui::Button("Load Vehicle")) {
			char* activeSect = 0;
			activeSect = bundleFile.V36Bundle->getFileData(0);

			FreeVehicleWindowVehicleMemory();

			// Need to quickly grab the number of parts first in order to allocate memort
			unsigned short numOfParts = 0;

			memcpy(&numOfParts, activeSect, sizeof(unsigned short));

			numOfParts = flipEndian(numOfParts);
			PRINT("Loading vehicle from file \"%s\"\nTotal Vehicle Filesize = %d.\n", lbl, numOfParts);

			AllocateVehicleWindowVehicleMemory(numOfParts);
			GetVehicleWindowVehiclePtr()->ReadVehicle(activeSect, false);

			SetupVehicleEditorWindow(false, lbl);
		}
		break;
	case 0x1:
		//Failsafe
		if (activeTex == nullptr) {
			activeTex = new Texture();
		}

		// If we've loaded up a new file, refresh the display.
		if (activeTex->refresh) {
			activeTex->isPinataTex = false;

			int32_t sectMain = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* dataSect = bundleFile.V36Bundle->getFileData(sectMain);

			if (strcmp(dataSect, "texture") == 0)
			{
				activeTex->ReadTextureInfo(dataSect);
			}
			else
			{
				activeTex->pinataTexture.ReadTextureInfo(dataSect, bundleFile.V36Bundle->header.byteswapFlags);
				activeTex->headerSect.width = activeTex->pinataTexture.width;
				activeTex->headerSect.height = activeTex->pinataTexture.height;
				activeTex->headerSect.format = Pinata::ConvertVPFormatToD3D9Format(activeTex->pinataTexture.format);
				activeTex->headerSect.numFrames = activeTex->pinataTexture.numFrames;
				activeTex->isPinataTex = true;

				ReadPinataTexture();
			}

			free(dataSect);

			activeTex->refresh = false;
		}

		if (ImGui::Button("Export Texture")) {
			char* outPath;

			if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
				try {
					ExportXenonTextures(outPath, lbl);
				}
				catch (int32_t err) {
					ASSERT("An error occured while trying to export the image. Error Code 0x%08x.\n", err);
				}
			}
		}

		ImGui::SeparatorText("Texture Info");
		if (!activeTex->isPinataTex) {
			ImGui::Text("Format: %s (%08X)", d3d9::GetTextureFormatName(activeTex->headerSect.format), activeTex->headerSect.format);
			ImGui::Text("Width/Height: %d / %d", activeTex->headerSect.width, activeTex->headerSect.height);
			ImGui::Text("Frame Count: %d", activeTex->headerSect.image);
		}
		else {
			ImGui::Text("Format: %s (%08X)", d3d9::GetTextureFormatName(Pinata::ConvertVPFormatToD3D9Format(activeTex->pinataTexture.format)), activeTex->pinataTexture.format);
			ImGui::Text("Width/Height: %d / %d", activeTex->pinataTexture.width, activeTex->pinataTexture.height);
			ImGui::Text("FPS: %d", activeTex->pinataTexture.framesPerSecond);
			ImGui::Text("Num Frames: %d", activeTex->pinataTexture.numFrames);
		}

		if (tempTexInt != -1) {
			ImGui::Image(tempTexInt, ImVec2(activeTex->headerSect.width, activeTex->headerSect.height));
		}
		break;
	case 0xD:
		if (ImGui::Button("Load Marker File")) {
			char* activeSect = 0;
			activeSect = bundleFile.V36Bundle->getFileData(0);
			PRINT("Loading marker data from file \"%s\".\n", lbl);

			SetupLoadingPromptWidget("Currently loading the marker file. Please wait.");
			std::thread(&readMarkerFile, activeSect).detach();
		}
		break;
	case 0x11:
		if (ImGui::Button("Load Localization Text")) {
			char* activeSect = 0;
			activeSect = bundleFile.V36Bundle->getFileData(0);

			SetupLoadingPromptWidget("Currently loading the loctext file. Please wait.");
			printf("Loading loctext from file \"%s\".\n", lbl);
			std::thread(&readLoctextFile, activeSect, bundleFile.V36Bundle->header.byteswapFlags).detach();
			AssignLoctextFilename(lbl);
		}
		break;
	case 0x19:
		if (ImGui::Button("Load Script")) {
			char* activeSect = 0;
			activeSect = bundleFile.V36Bundle->getFileData(0);

			GetScriptEditorWindowParameters()->isFileActive = false;

			GetScriptEditorWindowParameters()->activeScript.ReadScriptFile(activeSect);

			GetScriptEditorWindowParameters()->isFileActive = true;

			SetupScriptEditorWindow(false);
		}
		break;
	case 0x3D:
		if (ImGui::Button("Load Challenge File")) {
			char* activeSect = 0;
			activeSect = bundleFile.V36Bundle->getFileData(0);

			PRINT("Loading challenge data from file \"%s\".\n", lbl);
			int32_t count = 0;
			int32_t offs = 0;

			ChallengeNullDef* baseData = new ChallengeNullDef();

			PRINT("Challenge File Data -> {\n");

			while (count < 65535) {

				count++;
				baseData->ParseHeader(activeSect + offs);
				PRINT("Entry %05d\t->\t[%s (%d) Group %d ", count, dbChallengeNames[baseData->header.reqId], baseData->header.reqId, baseData->header.taskID);

				PRINT("Parameters:");

				switch (baseData->header.reqId) {
				case dbChallengeRequirement_Common: {
					ChallengeCommonDef* commonData = new ChallengeCommonDef();
					commonData->ParseCommon(activeSect + offs);
					PRINT("\n\tWorld %s\n\tChallenge %s\n\tGame Style %s", commonData->worldNameTag, commonData->challengeTag, commonData->gameStyleTag);
					PRINT("\n\tMin T.T. Time: %02d:%02d ", ((int)commonData->ttMinTime - ((int)commonData->ttMinTime % 60)) / 60, (int)commonData->ttMinTime % 60);
					PRINT("\n\tMax T.T. Min Jiggy Time: %02d:%02d ", ((int)commonData->ttMaxJiggyMinTime - ((int)commonData->ttMaxJiggyMinTime % 60)) / 60, (int)commonData->ttMaxJiggyMinTime % 60);
					PRINT("\n\tMax Jiggy Min Notes Time: %02d:%02d ", ((int)commonData->jiggyMaxNotesMinTime - ((int)commonData->jiggyMaxNotesMinTime % 60)) / 60, (int)commonData->jiggyMaxNotesMinTime % 60);
					PRINT("\n\tMax Notes Time: %02d:%02d ", ((int)commonData->notesMaxTime - ((int)commonData->notesMaxTime % 60)) / 60, (int)commonData->notesMaxTime % 60);
					delete(commonData);
				}
												  break;
				case dbChallengeRequirement_StayInVehicle: {
					challengeStayInVehicle* stayInVehData = new challengeStayInVehicle();
					stayInVehData->ParseStayInVehicle(activeSect + offs);

					PRINT("Can Player Get Out - %s, Can Baddies Get Out - %s ", stayInVehData->canPlayersGetOut == 1 ? "YES" : "NO", stayInVehData->canBaddiesGetOut == 1 ? "YES" : "NO");
					delete(stayInVehData);
				}
														 break;
				}

				PRINT("] ]\n");

				offs += baseData->header.size;



				if (baseData->header.reqId == dbChallengeRequirement_NULL) break;
			}
			PRINT("}\n");

			delete(baseData);
			free(activeSect);
		}
		break;
	}

}

void displayActiveBundleV36Property() {
	if (fileIdx == -1) return;

	char lbl[1024];
	char type[32];
	char domain[16];

	int32_t totalFileSize = 0;
	ImGui::SeparatorText("General File Properties");

	char* tStamp = { 0 };
	char* suffix = { 0 };
	memset(lbl, 0, 1024);
	memset(type, 0, 32);
	memset(domain, 0, 16);

	char* ptr = strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], "aid_");
	if (ptr != NULL) {
		strcpy(lbl, ptr);
		assetGetTypeFromString(lbl + 4, type);
		//assetGetTypeFromString(lbl + 4 + strlen(type) + 1, domain);
	}
	else {
		ptr = strrchr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], '\\');
		if (ptr != NULL) {
			strcpy(lbl, ptr + 1);
		}
		else {
			strcpy(lbl, bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1]);
		}
	}

	if (strchr(lbl, ',') != NULL) {
		strtok(lbl, ",");

		tStamp = strtok(NULL, ",");
		suffix = strtok(NULL, ",");
	}

	if (strchr(lbl, '\\') != NULL) {
		strtok(lbl, "\\");
	}

	float pos = ImGui::GetCursorPosY();

	ImGui::Text("Filename: ");
	ImGui::SameLine(0, -0.25f);
	ImGui::SetCursorPosY(pos - 3);
	ImGui::InputText("##xxlbl", lbl, strlen(lbl) + 1, ImGuiInputTextFlags_ReadOnly);

	if (activeManifest != nullptr) {
		uint32_t fileHash = activeManifest->GetAidHash(fileId);

		if (fileHash != 0) {
			pos = ImGui::GetCursorPosY();

			ImGui::SetCursorPosY(pos + 3);
			ImGui::Text("Aid Hash: ");
			ImGui::SameLine(0, -0.25f);
			ImGui::SetCursorPosY(pos);
			ImGui::InputScalar("##xxhash", ImGuiDataType_U32, &fileHash, 0, 0, "%08X", ImGuiInputTextFlags_ReadOnly);
		}
	}

	if (tStamp != NULL) {
		std::time_t stamp = atol(tStamp);
		//std::time_t time = std::time(&stamp);
		ImGui::Text("Timestamp: %s -> %s", tStamp, ctime(&stamp));
	}

	if (suffix != NULL) {
		ImGui::Text("Suffix: %s", suffix);
	}

	ImGui::Text("Sections: ");
	ImGui::SameLine();

	for (int32_t s = 0; s < bundleFile.V36Bundle->header.numSections; s++) {
		if (bundleFile.V36Bundle->sectionTable.fileInfos[s].asset == fileIdx) {
			totalFileSize = totalFileSize + bundleFile.V36Bundle->sectionTable.fileInfos[s].size;
			char* label = bundleFile.V36Bundle->sectionTable.sectionLabels[bundleFile.V36Bundle->sectionTable.fileInfos[s].sectionType - 1].label;
			ImGui::Text("%s ", label);
			ImGui::SameLine();
		}
	}

	ImGui::NewLine();
	ImGui::Text("Total File Size: %d", totalFileSize);

	ImGui::SeparatorText("Sections");

	for (int32_t s = 0; s < bundleFile.V36Bundle->header.numSections; s++) {
		if (bundleFile.V36Bundle->sectionTable.fileInfos[s].asset == fileIdx) {
			char* label = bundleFile.V36Bundle->sectionTable.sectionLabels[bundleFile.V36Bundle->sectionTable.fileInfos[s].sectionType - 1].label;

			char popupID[48] = { 0 };
			sprintf(popupID, "filedropdown%s", label);
			if (ImGui::Button(label)) {
				ImGui::OpenPopup(popupID, ImGuiPopupFlags_NoReopen);
			}
			if(ImGui::BeginPopup(popupID)) {
				if (ImGui::Button("Export Section")) {
					char* activeSect = 0;
					activeSect = bundleFile.V36Bundle->getFileData(s);

					char file[1024];
					memset(file, 0, 1024);

					char type[16];
					if (ptr != nullptr) {
						assetGetTypeFromString(lbl + 4, type);

						if (strcmp(type, "texture") == 0) {
							strtok(lbl, "\\");
						}
					}

					strcat(file, lbl);
					strcat(file, label);

					writeDataToFile(lbl, label, activeSect, bundleFile.V36Bundle->sectionTable.fileInfos[s].size);
					free(activeSect);
				}

				ImGui::BeginDisabled(imGuiWindowInfo.streamBundleSelectedBundle != -1);
				if (ImGui::Button("Import Section")) {
					char* importPath;

					if (NFD_OpenDialog(&importPath, NULL, 0, "") == NFD_OKAY) {
						BufferedSave savedFile;

						FILE* importedFile = fopen(importPath, "rb");

						fseek(importedFile, 0L, SEEK_END);
						int32_t len = ftell(importedFile);
						fseek(importedFile, 0L, SEEK_SET);

						savedFile.savedData = (char*)malloc(len);

						fread(savedFile.savedData, 1, len, importedFile);
						fclose(importedFile);
						savedFile.dataSize = len;
						savedFile.fileId = bundleFile.V36Bundle->sectionTable.fileInfos[s].asset;
						savedFile.sect = bundleFile.V36Bundle->sectionTable.fileInfos[s].sectionType;

						bundleSetup.AddToSaveBuffer(savedFile);
					}
				}
				ImGui::EndDisabled();
				ImGui::EndPopup();
			}
			ImGui::SameLine();
		}
	}
	ImGui::NewLine();

	ImGui::SeparatorText("Asset Type");

	switch (assetType)
	{
	case 0:
		if (ImGui::Button("Load Vehicle")) {
			int32_t sectMain = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* activeSect = bundleFile.V36Bundle->getFileData(sectMain);

			FreeVehicleWindowVehicleMemory();

			// Need to quickly grab the number of parts first in order to allocate memort
			unsigned short numOfParts = 0;

			memcpy(&numOfParts, activeSect, sizeof(unsigned short));

			numOfParts = flipEndian(numOfParts);
			PRINT("Loading vehicle from file \"%s\"\nTotal Vehicle Filesize = %d.\n", lbl, numOfParts);

			AllocateVehicleWindowVehicleMemory(numOfParts);
			GetVehicleWindowVehiclePtr()->ReadVehicle(activeSect, false);

			SetupVehicleEditorWindow(false, lbl);
		}
		break;
	case 0x1:
		//Failsafe
		if (activeTex == nullptr) {
			activeTex = new Texture();
		}

		// If we've loaded up a new file, refresh the display.
		if (activeTex->refresh) {
			activeTex->isPinataTex = false;
			
			int32_t sectMain = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* dataSect = bundleFile.V36Bundle->getFileData(sectMain);
			
			if (strcmp(dataSect, "texture") == 0)
			{
				activeTex->ReadTextureInfo(dataSect);
			}
			else
			{
				activeTex->pinataTexture.ReadTextureInfo(dataSect, bundleFile.V36Bundle->header.byteswapFlags);
				activeTex->headerSect.width = activeTex->pinataTexture.width;
				activeTex->headerSect.height = activeTex->pinataTexture.height;
				activeTex->headerSect.format = Pinata::ConvertVPFormatToD3D9Format(activeTex->pinataTexture.format);
				activeTex->headerSect.numFrames = activeTex->pinataTexture.numFrames;
				activeTex->isPinataTex = true;

				ReadPinataTexture();
			}

			free(dataSect);

			activeTex->refresh = false;
		}

		if (ImGui::Button("Export Texture")) {
			char* outPath;

			if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
				try {
					ExportXenonTextures(outPath, lbl);
				}
				catch (int32_t err) {
					ASSERT("An error occured while trying to export the image. Error Code 0x%08x.\n", err);
				}
			}
		}

		ImGui::SeparatorText("Texture Info");
		if (!activeTex->isPinataTex) {
			ImGui::Text("Format: %s (%08X)", d3d9::GetTextureFormatName(activeTex->headerSect.format), activeTex->headerSect.format);
			ImGui::Text("Width/Height: %d / %d", activeTex->headerSect.width, activeTex->headerSect.height);
			if (activeTex->headerSect.flags != 0 && (activeTex->headerSect.flags & 4) == 0) {
				ImGui::Text("Frame Count: %d", activeTex->headerSect.image);
			}
			if (activeTex->headerSect.mipOffset != -1) {
				ImGui::Text("Mipmapped");
			}
		}
		else {
			ImGui::Text("Format: %s (%08X)", d3d9::GetTextureFormatName(Pinata::ConvertVPFormatToD3D9Format(activeTex->pinataTexture.format)), activeTex->pinataTexture.format);
			ImGui::Text("Width/Height: %d / %d", activeTex->pinataTexture.width, activeTex->pinataTexture.height);
			ImGui::Text("FPS: %d", activeTex->pinataTexture.framesPerSecond);
			ImGui::Text("Num Frames: %d", activeTex->pinataTexture.numFrames);
		}

		if (tempTexInt != -1) {
			int16_t width = activeTex->headerSect.width;
			int16_t height = activeTex->headerSect.height;
			int16_t roundedWidth = activeTex->headerSect.width;
			int16_t roundedHeight = activeTex->headerSect.height;

			switch (activeTex->headerSect.format)
			{
			case d3d9::D3DFMT_DXT1:
			case d3d9::D3DFMT_LIN_DXT1:
			case d3d9::D3DFMT_DXT3:
			case d3d9::D3DFMT_LIN_DXT3:
			case d3d9::D3DFMT_DXT3A:
			case d3d9::D3DFMT_LIN_DXT3A:
			case d3d9::D3DFMT_DXT5:
			case d3d9::D3DFMT_LIN_DXT5:
			case d3d9::D3DFMT_DXT5A:
			case d3d9::D3DFMT_LIN_DXT5A:
			case d3d9::D3DFMT_DXN:
			case d3d9::D3DFMT_LIN_DXN:
			{
				int32_t remainW = width % 128;
				int32_t remainH = height % 128;
				if (remainW != 0)
				{
					roundedWidth = width + (128 - remainW);
				}
				if (remainH != 0)
				{
					roundedHeight = height + (128 - remainH);
				}
			}
			break;
			case d3d9::D3DFMT_A8R8G8B8:
			case d3d9::D3DFMT_LIN_A8R8G8B8:
			case d3d9::D3DFMT_A8B8G8R8:
			case d3d9::D3DFMT_LIN_A8B8G8R8:
			case d3d9::D3DFMT_X8R8G8B8:
			case d3d9::D3DFMT_LIN_X8R8G8B8:
			{
				int multiple = 16;
				if (!activeTex->isPinataTex)
				{
					multiple = 64;
				}
				int32_t remainW = width % multiple;
				int32_t remainH = height % multiple;
				if (remainW != 0)
				{
					roundedWidth = width + (multiple - remainW);
				}
				if (remainH != 0)
				{
					roundedHeight = height + (multiple - remainH);
				}
			}
			break;
			}

			if (width > 128 || height > 128) {
				width = width / 2;
				height = height / 2;
			}

			ImGui::Image(tempTexInt, ImVec2(width, height), ImVec2(0,0), ImVec2((float)activeTex->headerSect.width / (float)roundedWidth, (float)activeTex->headerSect.height / (float)roundedHeight));
		}
		break;
	case 0xD:
		if (ImGui::Button("Load Marker File")) {
			int32_t sectMain = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* activeSect = bundleFile.V36Bundle->getFileData(sectMain);
			PRINT("Loading marker data from file \"%s\".\n", lbl);

			SetupLoadingPromptWidget("Currently loading the marker file. Please wait.");
			std::thread(&readMarkerFile, activeSect).detach();
		}
		break;
	case 0x11:
		if (ImGui::Button("Load Localization Text")) {
			int32_t sectMain = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* activeSect = bundleFile.V36Bundle->getFileData(sectMain);

			SetupLoadingPromptWidget("Currently loading the loctext file. Please wait.");
			printf("Loading loctext from file \"%s\".\n", lbl);
			std::thread(&readLoctextFile, activeSect, bundleFile.V36Bundle->header.byteswapFlags).detach();
			AssignLoctextFilename(lbl);
		}
		break;
	case 0x19:
		if (ImGui::Button("Load Script")) {
			int32_t sectMain = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* activeSect = bundleFile.V36Bundle->getFileData(sectMain);

			GetScriptEditorWindowParameters()->isFileActive = false;

			GetScriptEditorWindowParameters()->activeScript.ReadScriptFile(activeSect);

			GetScriptEditorWindowParameters()->isFileActive = true;

			SetupScriptEditorWindow(false);
		}
		break;
	case 0x3D:
		if (ImGui::Button("Load Challenge File")) {
			int32_t sectMain = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* activeSect = bundleFile.V36Bundle->getFileData(sectMain);

			PRINT("Loading challenge data from file \"%s\".\n", lbl);
			int32_t count = 0;
			int32_t offs = 0;

			ChallengeNullDef* baseData = new ChallengeNullDef();

			PRINT("Challenge File Data -> {\n");

			while (count < 65535) {
				
				count++;
				baseData->ParseHeader(activeSect + offs);
				PRINT("Entry %05d\t->\t[%s (%d) Group %d ", count, dbChallengeNames[baseData->header.reqId], baseData->header.reqId, baseData->header.taskID);

				PRINT("Parameters:");

				switch (baseData->header.reqId) {
				case dbChallengeRequirement_Common: {
					ChallengeCommonDef* commonData = new ChallengeCommonDef();
					commonData->ParseCommon(activeSect + offs);
					PRINT("\n\tWorld %s\n\tChallenge %s\n\tGame Style %s", commonData->worldNameTag, commonData->challengeTag, commonData->gameStyleTag);
					PRINT("\n\tMin T.T. Time: %02d:%02d ", ((int)commonData->ttMinTime - ((int)commonData->ttMinTime % 60)) / 60, (int)commonData->ttMinTime % 60);
					PRINT("\n\tMax T.T. Min Jiggy Time: %02d:%02d ", ((int)commonData->ttMaxJiggyMinTime - ((int)commonData->ttMaxJiggyMinTime % 60)) / 60, (int)commonData->ttMaxJiggyMinTime % 60);
					PRINT("\n\tMax Jiggy Min Notes Time: %02d:%02d ", ((int)commonData->jiggyMaxNotesMinTime - ((int)commonData->jiggyMaxNotesMinTime % 60)) / 60, (int)commonData->jiggyMaxNotesMinTime % 60);
					PRINT("\n\tMax Notes Time: %02d:%02d ", ((int)commonData->notesMaxTime - ((int)commonData->notesMaxTime % 60)) / 60, (int)commonData->notesMaxTime % 60);
					delete(commonData);
				}
				break;
				case dbChallengeRequirement_StayInVehicle: {
					challengeStayInVehicle* stayInVehData = new challengeStayInVehicle();
					stayInVehData->ParseStayInVehicle(activeSect + offs);

					PRINT("Can Player Get Out - %s, Can Baddies Get Out - %s ", stayInVehData->canPlayersGetOut == 1 ? "YES" : "NO", stayInVehData->canBaddiesGetOut == 1 ? "YES" : "NO");
					delete(stayInVehData);
				}
				break;
				}

				PRINT("] ]\n");

				offs += baseData->header.size;
				
				

				if (baseData->header.reqId == dbChallengeRequirement_NULL) break;
			}
			PRINT("}\n");
			
			delete(baseData);
			free(activeSect);
		}
		break;
	}
}

void displayActiveBundleV40Property() {
	if (fileIdx == -1) return;

	char* tStamp = { 0 };
	char* suffix = { 0 };
	char lbl[1024];
	char typeStr[32];

	char type = -1;

	int32_t totalFileSize = 0;
	ImGui::SeparatorText("General File Properties");

	memset(lbl, 0, 1024);
	memset(typeStr, 0, 32);

	char* ptr = strstr(bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], "AMID_");
	if (ptr != NULL) {
		strcpy(lbl, ptr);
		assetGetTypeFromString(lbl + 0x9, typeStr);
		type = GetAssetIDFromType_KinectSports(typeStr);
	}
	else {
		ptr = strrchr(bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], '\\');
		if (ptr != NULL) {
			strcpy(lbl, ptr + 1);
		}
		else {
			strcpy(lbl, bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1]);
		}
	}

	if (strchr(lbl, ',') != NULL) {
		strtok(lbl, ",");

		tStamp = strtok(NULL, ",");
		suffix = strtok(NULL, ",");
	}

	float pos = ImGui::GetCursorPosY();

	ImGui::Text("Filename: ");
	ImGui::SameLine(0, -0.25f);
	ImGui::SetCursorPosY(pos - 3);
	ImGui::InputText("##xxlbl", lbl, ImGuiInputTextFlags_ReadOnly);

	if (activeManifest != nullptr) {
		uint32_t fileHash = activeManifest->GetAidHash(fileId);

		if (fileHash != 0) {
			pos = ImGui::GetCursorPosY();

			ImGui::SetCursorPosY(pos + 3);
			ImGui::Text("Aid Hash: ");
			ImGui::SameLine(0, -0.25f);
			ImGui::SetCursorPosY(pos);
			ImGui::InputScalar("##xxhash", ImGuiDataType_U32, &fileHash, 0, 0, "%08X", ImGuiInputTextFlags_ReadOnly);

			type = (fileHash & 0xFF000000) >> 24;
		}
	}

	if (activeManifest == nullptr && imGuiWindowInfo.streamBundleSelectedItem != -1) {
		uint32_t fileHash = streamBundleFile.fileEntries[imGuiWindowInfo.streamBundleSelectedItem].assetId;

		if (fileHash != 0) {
			pos = ImGui::GetCursorPosY();

			ImGui::SetCursorPosY(pos + 3);
			ImGui::Text("Aid Hash: ");
			ImGui::SameLine(0, -0.25f);
			ImGui::SetCursorPosY(pos);
			ImGui::InputScalar("##xxhash", ImGuiDataType_U32, &fileHash, 0, 0, "%08X", ImGuiInputTextFlags_ReadOnly);

			type = (fileHash & 0xFF000000) >> 24;
		}
	}

	if (tStamp != NULL) {
		std::time_t stamp = atol(tStamp);
		//std::time_t time = std::time(&stamp);
		ImGui::Text("Timestamp: %s -> %s", tStamp, ctime(&stamp));
	}

	if (suffix != NULL) {
		ImGui::Text("Suffix: %s", suffix);
	}

	ImGui::SeparatorText("Sections");

	for (int32_t s = 0; s < bundleFile.V40Bundle->header.numSections; s++) {
		int idx = bundleFile.V40Bundle->getFileInfoIdxFromFileIdx(fileId, s);
		if (idx == -1) continue;

		totalFileSize += bundleFile.V40Bundle->sectionTable.fileInfos[idx].size;

		char* label = bundleFile.V40Bundle->sectionTable.sectionLabels[s].label;

		char popupID[48] = { 0 };
		sprintf(popupID, "filedropdown%s", label);
		if (ImGui::Button(label)) {
			ImGui::OpenPopup(popupID, ImGuiPopupFlags_NoReopen);
		}
		if (ImGui::BeginPopup(popupID)) {
			if (ImGui::Button("Export Section")) {
				char* activeSect = bundleFile.V40Bundle->getFileData(idx);

				if (activeSect == nullptr) {
					FireMessageF("Export Error", "Failed to obtain %s for the file %s.", ErrorType_Error, label, lbl);
					break;
				}

				char file[1024];
				memset(file, 0, 1024);

				char type[16];
				if (ptr != nullptr) {
					assetGetTypeFromString(lbl + 4, type);

					if (strcmp(type, "texture") == 0) {
						strtok(lbl, "\\");
					}
				}

				strcat(file, lbl);
				strcat(file, label);

				writeDataToFile(lbl, label, activeSect, bundleFile.V40Bundle->sectionTable.fileInfos[idx].size);
				free(activeSect);
			}

			ImGui::BeginDisabled(imGuiWindowInfo.streamBundleSelectedBundle != -1);
			if (ImGui::Button("Import Section")) {
				char* importPath;

				if (NFD_OpenDialog(&importPath, NULL, 0, "") == NFD_OKAY) {
					BufferedSave savedFile;

					FILE* importedFile = fopen(importPath, "rb");

					fseek(importedFile, 0L, SEEK_END);
					int32_t len = ftell(importedFile);
					fseek(importedFile, 0L, SEEK_SET);

					savedFile.savedData = (char*)malloc(len);

					fread(savedFile.savedData, 1, len, importedFile);
					fclose(importedFile);
					savedFile.dataSize = len;
					savedFile.fileId = bundleFile.V40Bundle->sectionTable.fileInfos[idx].asset;
					savedFile.sect = bundleFile.V40Bundle->sectionTable.fileInfos[idx].sectionType;

					bundleSetup.AddToSaveBuffer(savedFile);
				}
			}
			ImGui::EndDisabled();
			ImGui::EndPopup();
		}
		ImGui::SameLine();
	}

	ImGui::NewLine();
	ImGui::Text("Total File Size: %d", totalFileSize);

	ImGui::SeparatorText("File Options");

	if (type == -1 && assetType != 133) {
		type = assetType;
	}

	if (type != -1) {
		ImGui::Text("Type: %s", kinectSports_AssetArray[type]);
	}

	switch (type) {
	case 0x11: {
		if (ImGui::Button("Load Localization Text")) {
			int idx = bundleFile.V40Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* activeSect = bundleFile.V40Bundle->getFileData(idx);

			if (activeSect != nullptr) {
				SetupLoadingPromptWidget("Currently loading the loctext file. Please wait.");
				printf("Loading loctext from file \"%s\".\n", lbl);
				std::thread(&readLoctextFile, activeSect, bundleFile.V40Bundle->header.byteswapFlags).detach();
				AssignLoctextFilename(lbl);
			}
		}
	}
		break;
	case 0x19: {
		if (ImGui::Button("Load Script")) {
			int idx = bundleFile.V40Bundle->getFileInfoIdxFromFileIdx(fileId, 0);
			char* activeSect = bundleFile.V40Bundle->getFileData(idx);

			if (activeSect != nullptr) {
				if (activeScript != nullptr) {
					free(activeScript);
					activeScript = nullptr;
				}

				PRINT("Loading script from file \"%s\"\n", lbl);
				activeScript = (Script*)malloc(bundleFile.V40Bundle->sectionTable.fileInfos[idx].size);
				activeScript->ReadScript(activeSect);

				imGuiWindowInfo.showScriptEditor = true;
			}
		}
	}
		break;
	}
}

void displayActiveBundleV31Property() {
	if (fileId == -1) return;
	ImGui::SeparatorText("Bundle Information");

	/*switch (bundleFile.V31Bundle->type) {
	case V31_Texture:
		ImGui::Text("Type: Texture");
		break;
	case V31_ConkerText:
		ImGui::Text("Type: Text Bank (Conker L&R)");
		break;
	case V31_Text:
		ImGui::Text("Type: Text Bank");
		break;
	case V31_PDZPackage:
		ImGui::Text("Type: Perfect Dark Zero Package");
		break;
	case V31_KameoDB:
		ImGui::Text("Type: Kameo Database");
		break;
	}*/

	int32_t idData = 0;

	ImGui::Text("Export Available Sections:");

	ImGui::PushID("export");
	for (int32_t i = 0; i < bundleFile.V31Bundle->header.numSectionTypes; i++) {
		if (bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileIdx, i + 1) == -1) continue;
		ImGui::PushID(i);
		ImGui::SameLine();
		if (ImGui::Button(bundleFile.V31Bundle->sectionEntries[i].sectionType)) {
			int32_t currentIdx = bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileIdx, i + 1);
			char* activeSect = bundleFile.V31Bundle->getFileData(currentIdx);

			writeDataToFile("export", bundleFile.V31Bundle->sectionEntries[i].sectionType, activeSect, bundleFile.V31Bundle->fileInfoTable.fileInfoEntries[currentIdx].size);
		}
		ImGui::PopID();
	}
	ImGui::PopID();

	// Getting rid of this for now as we're no longer relying on the filename (Shouldn't be entirely relying on the filename anyways)
	//if (bundleFile.V31Bundle->fileInfoTable.debugTable.sizeOfStringTable == 0) return; // no files for u 

	switch (assetType) {
	case V31_Texture: {
		ImGui::SeparatorText("File Options");
		// If we've loaded up a new file, refresh the display.
		if (activeXboxTex.refresh) {
			int32_t currentIdx = bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileIdx, 1);
			char* dataSect = bundleFile.V31Bundle->getFileData(currentIdx);

			if (strncmp(dataSect, "texture", 8) == 0) {
				if (strncmp(dataSect + 8, "04.05.05.0032", 0x10) == 0) {
					activeXboxTex.ParseTextureHeader(dataSect + 0x18, bundleFile.V31Bundle->header.byteswapFlags); // Perfect Dark Zero
				}
				else {
					activeXboxTex.ParseTextureHeader(dataSect + 0x20, bundleFile.V31Bundle->header.byteswapFlags); // Conker: Live & Reloaded
				}
			}
			else {
				activeXboxTex.ParseTextureHeader(dataSect, bundleFile.V31Bundle->header.byteswapFlags);
			}

			int32_t currentGpuIdx = bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileIdx, 2);
			char* gpuSect = bundleFile.V31Bundle->getFileData(currentGpuIdx);

			if (strncmp(dataSect, "texture", 8) == 0 && strncmp(dataSect + 8, "04.05.05.0032", 0x10) != 0) {
				ReadConkerLiveReloadedTexture(gpuSect);
			}

			activeXboxTex.refresh = false;

			free(dataSect);
			free(gpuSect);
		}

		if (ImGui::Button("Export Texture")) {
			char* outPath;
			char filePath[2048];

			if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
				memset(filePath, 0, 2048);

				if (fileId < bundleFile.V31Bundle->fileInfoTable.debugTable.sizeOfStringTable) {
					char* name = strrchr(bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId], '\\');
					sprintf(filePath, "%s\\%s.png", outPath, name + 1);
				}
				else {
					sprintf(filePath, "%s\\exported_image.png", outPath);
				}

				int32_t currentGpuIdx = bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileIdx, 2);
				char* texData = bundleFile.V31Bundle->getFileData(currentGpuIdx);

				unsigned char* imgData = nullptr;
				if (bundleFile.V31Bundle->header.byteswapFlags) {
					imgData = GetRawImageData_Xenon(texData, activeXboxTex.header.width, activeXboxTex.header.height, activeXboxTex.header.format);
				}
				else {
					imgData = GetRawImageData_Base(texData, activeXboxTex.header.width, activeXboxTex.header.height, activeXboxTex.header.format);
				}

				if (activeXboxTex.header.format == d3d8::D3DFMT_B8G8R8A8 || activeXboxTex.header.format == d3d8::D3DFMT_LIN_B8G8R8A8) {
					stbi__bgra_to_rgba(imgData, activeXboxTex.header.width, activeXboxTex.header.height, 4);
				}

				if (imgData != nullptr) {
					int32_t success = stbi_write_png(filePath, activeXboxTex.header.width, activeXboxTex.header.height, 4, imgData, activeXboxTex.header.width * 4);

					if (success != 0) {
						printf("Image has been successfully exported.\n");
					}
					else {
						printf("An error occured while trying to export the image.\n");
					}
				}
				else {
					printf("An error occured while trying to parse the image data.\n");
				}

				free(texData);
				free(imgData);
			}

		}

		ImGui::SeparatorText("Texture Info");
		if (bundleFile.V31Bundle->header.byteswapFlags) {
			ImGui::Text("Format: 0x%02X (%s)", activeXboxTex.header.format, d3d9::GetTextureFormatName(activeXboxTex.header.format));
			ImGui::Text("Width/Height: %d / %d", activeXboxTex.header.width, activeXboxTex.header.height);
		}
		else {
			ImGui::Text("Format: 0x%02X (%s)", activeXboxTex.header.format, d3d8::GetTextureFormatName(activeXboxTex.header.format));
			ImGui::Text("Width/Height: %d / %d", activeXboxTex.header.width, activeXboxTex.header.height);
		}
		ImGui::SeparatorText("Texture View");

		if (tempTexInt != -1) {
			int32_t width = activeXboxTex.header.width;
			int32_t height = activeXboxTex.header.height;

			if (activeXboxTex.header.width > 128 || activeXboxTex.header.height > 128) {
				width = activeXboxTex.header.width / 2;
				height = activeXboxTex.header.height / 2;
			}

			if (activeXboxTex.header.width > 256 || activeXboxTex.header.height > 256) {
				width = activeXboxTex.header.width / 4;
				height = activeXboxTex.header.height / 4;
			}
			ImGui::Image(tempTexInt, ImVec2(width, height));
		}
		}
		break;
	case V31_ConkerText:
	case V31_Text: {
		ImGui::SeparatorText("File Options");
		if (ImGui::Button("Load Localization Text")) {
			char* activeSect = bundleFile.V31Bundle->getSectionData(0);

			SetupLoadingPromptWidget("Currently loading the loctext file. Please wait.");
			std::thread(&readLoctextFile, activeSect, bundleFile.V31Bundle->header.byteswapFlags).detach();
			if (bundleFile.V31Bundle->fileInfoTable.debugTable.sizeOfStringTable != 0) {
				char filename[128] = { 0 };
				strncpy(filename, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId], 127);
				AssignLoctextFilename("default.str");
			}
			else {
				AssignLoctextFilename("default.str");
			}
			//getLoctextWindowParams()->activeLoctext->startEndianness = bundleFile.V31Bundle->header.byteswapFlags;
		}
		}
		break;
	case V31_PDZPackage: {

		ImGui::SeparatorText("File Options");
		char lbl[1024];
		char* ptr = strrchr(bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId], '\\');
		if (ptr != NULL) {
			strcpy(lbl, ptr + 1);
		}
		else {
			strcpy(lbl, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId]);
		}

		float pos = ImGui::GetCursorPosY();

		ImGui::Text("Filename: ");
		ImGui::SameLine(0, -0.25f);
		ImGui::SetCursorPosY(pos - 3);
		ImGui::InputText("##xxlbl", lbl, ImGuiInputTextFlags_ReadOnly);

		if (ptr != NULL) {
			char path[1024];
			int32_t len = ptr - bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId];
			memset(path, 0, 1024);

			strncpy(path, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[fileId], len);

			pos = ImGui::GetCursorPosY();

			ImGui::SetCursorPosY(pos + 3);
			ImGui::Text("Filepath: ");
			ImGui::SameLine(0, -0.25f);
			ImGui::SetCursorPosY(pos);
			ImGui::InputText("##xxpath", path, ImGuiInputTextFlags_ReadOnly);
		}

		ImGui::SeparatorText("Export Options");
		if (fileId == 0) {
			ImGui::Text("Export Dark Package Contents:");

			if (ImGui::Button("Export")) {
				int32_t fileIDX = -1;

				char* outPath;

				if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
					char lbl[1024];
					char type[32];

					SetupLoadingBarPromptWidget("Exporting Dark Package Contents...", activeDarkPackageFile.header.numOfFiles);

					if ((fileIDX = bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileIdx, 1)), fileIDX != -1) {
						char* activeSect = bundleFile.V31Bundle->getFileData(fileIDX);

						for (int32_t i = 0; i < activeDarkPackageFile.header.numOfFiles; i++) {
							int32_t size = 0;
							if (activeDarkPackageFile.fileTable.entries[i].dataOffset != 0 && i + 1 >= activeDarkPackageFile.header.numOfFiles) {
								size = bundleFile.V31Bundle->fileInfoTable.fileInfoEntries[fileIDX].size - activeDarkPackageFile.fileTable.entries[i].dataOffset;
							}
							if (activeDarkPackageFile.fileTable.entries[i].dataOffset != 0 && i + 1 < activeDarkPackageFile.header.numOfFiles) {
								size = activeDarkPackageFile.fileTable.entries[i + 1].nameOffset - activeDarkPackageFile.fileTable.entries[i].dataOffset;
							}

							char* buf = new char[size];

							memcpy(buf, activeSect + activeDarkPackageFile.fileTable.entries[i].dataOffset, size);

							char* nameBuffer = new char[MAX_PATH];

							//activeDarkPackageFile.fileTable.fileNames[i]

							sprintf(nameBuffer, "%s\\", outPath);

							char* charBuffer = new char[1024];
							strcpy(charBuffer, activeDarkPackageFile.fileTable.fileNames[i]);

							char* tok = strtok(charBuffer, "_");

							while (tok != NULL) {
								strcat(nameBuffer, tok);
								std::filesystem::create_directory(nameBuffer);

								strcat(nameBuffer, "\\");
								tok = strtok(NULL, "_");
							}

							strcpy(charBuffer, activeDarkPackageFile.fileTable.fileNames[i]);
							char* xmlPtr = strtok(charBuffer, "_");
							xmlPtr = strtok(NULL, "_");

							sprintf(nameBuffer, "%sdefault.%s.bin", nameBuffer, xmlPtr);

							FILE* writeFile = fopen(nameBuffer, "wb");

							if (writeFile == NULL) {
								printf("An error occured while creating the output file (%s).\n", buf);
								return;
							}

							size_t written = fwrite(buf, sizeof(char), size, writeFile);

							if (written != size) {
								printf("An error occured while writing data to output file.\n");
							}

							int32_t flush = fflush(writeFile);

							if (flush != 0) {
								printf("An error occured while flushing data to output file.\n");
							}

							fclose(writeFile);

							delete[] charBuffer;
							delete[] nameBuffer;
							delete[] buf;
						}

						free(activeSect);
					}
				}

				CloseLoadingBarPromptWidget();
			}
		}

		ImGui::Text("Export Full File:");
		ImGui::SameLine();

		if (ImGui::Button("Export All Sections")) {
			int32_t fullFileSize = bundleFile.V31Bundle->GetTotalSizeOfContainedFile(fileId + 1);
			char* fullSect = (char*)malloc(fullFileSize);

			int32_t activeOffset = 0;
			for (int32_t i = 0; i < bundleFile.V31Bundle->header.numSectionTypes; i++) {
				int32_t idx = bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileId + 1, i + 1);

				if (idx == -1) break;

				char* activeSect = bundleFile.V31Bundle->getFileData(idx);
				memcpy(fullSect + activeOffset, activeSect, bundleFile.V31Bundle->fileInfoTable.fileInfoEntries[idx].size);
				activeOffset += bundleFile.V31Bundle->fileInfoTable.fileInfoEntries[idx].size;

				free(activeSect);
			}

			writeDataToFile(lbl, "", fullSect, fullFileSize);

			free(fullSect);
		}

		pos = ImGui::GetCursorPosY();
		ImGui::SetCursorPosY(pos - 5);
		ImGui::Text("or");

		ImGui::Text("Export Individual Sections:");

		for (int32_t i = 0; i < bundleFile.V31Bundle->header.numSectionTypes; i++) {
			int32_t fileIDX = -1;
			if ((fileIDX = bundleFile.V31Bundle->GetMatchingFileInfoIdx(fileIdx, i + 1)), fileIDX == -1) {
				continue;
			}

			ImGui::PushID(i);
			ImGui::SameLine();

			if (ImGui::Button(bundleFile.V31Bundle->sectionEntries[i].sectionType)) {
				char* activeSect = bundleFile.V31Bundle->getFileData(fileIDX);

				writeDataToFile(lbl, bundleFile.V31Bundle->sectionEntries[i].sectionType, activeSect, bundleFile.V31Bundle->fileInfoTable.fileInfoEntries[fileIDX].size);
			}

			ImGui::PopID();
		}
		}
		break;
	case V31_KameoDB: {
		ImGui::SeparatorText("File Options");
		char lbl[1024];
		char lblpath[1024];
		char* ptr = strrchr(activeKameoDBFile.fileTable.fileNames[fileId], '\\');
		if (ptr != NULL) {
			strcpy(lbl, ptr + 1);

			int32_t offs = ptr - activeKameoDBFile.fileTable.fileNames[fileId];
			strncpy_s(lblpath, 1024, activeKameoDBFile.fileTable.fileNames[fileId], offs);
		}
		else {
			strcpy(lbl, activeKameoDBFile.fileTable.fileNames[fileId]);
		}

		float pos = ImGui::GetCursorPosY();

		ImGui::Text("Filename: ");
		ImGui::SameLine(0, -0.25f);
		ImGui::SetCursorPosY(pos - 3);
		ImGui::InputText("##xxlbl", lbl, ImGuiInputTextFlags_ReadOnly);

		pos = ImGui::GetCursorPosY();

		ImGui::SetCursorPosY(pos + 3);
		ImGui::Text("Aid Hash: ");
		ImGui::SameLine(0, -0.25f);
		ImGui::SetCursorPosY(pos);
		ImGui::InputScalar("##xxhash", ImGuiDataType_U32, &activeKameoDBFile.fileTable.hashEntries[fileId].hash, 0, 0, "%08X", ImGuiInputTextFlags_ReadOnly);
		}
		break;
	}
}

void displayActiveBundleV26Property() {
	if (fileId == -1) return;

	ImGui::SeparatorText("File Options");

	char lbl[1024];
	char* ptr = strrchr(bundleFile.V26Bundle->fileInfoTable.debugTable.fileNames[fileId], '\\');
	if (ptr != NULL) {
		strcpy(lbl, ptr + 1);
	}
	else {
		strcpy(lbl, bundleFile.V26Bundle->fileInfoTable.debugTable.fileNames[fileId]);
	}

	float pos = ImGui::GetCursorPosY();

	ImGui::Text("Filename: ");
	ImGui::SameLine(0, -0.25f);
	ImGui::SetCursorPosY(pos - 3);
	ImGui::InputText("##xxlbl", lbl, ImGuiInputTextFlags_ReadOnly);

	ImGui::SeparatorText("Sections");

	for (int32_t s = 0; s < bundleFile.V26Bundle->header.numOfFileEntries; s++) {
		if (bundleFile.V26Bundle->fileInfoTable.fileInfoEntries[s].asset == fileIdx) {
			char* label = bundleFile.V26Bundle->sectionEntries[bundleFile.V26Bundle->fileInfoTable.fileInfoEntries[s].sectionType - 1].sectionName;

			char popupID[48] = { 0 };
			sprintf(popupID, "filedropdown%s", label);
			if (ImGui::Button(label)) {
				ImGui::OpenPopup(popupID, ImGuiPopupFlags_NoReopen);
			}
			if (ImGui::BeginPopup(popupID)) {
				if (ImGui::Button("Export Section")) {
					char* activeSect = 0;
					activeSect = bundleFile.V26Bundle->getFileData(s);

					char file[1024];
					memset(file, 0, 1024);

					strcat(file, lbl);
					strcat(file, label);

					writeDataToFile(lbl, label, activeSect, bundleFile.V26Bundle->fileInfoTable.fileInfoEntries[s].size);
					free(activeSect);
				}

				ImGui::BeginDisabled(imGuiWindowInfo.streamBundleSelectedBundle != -1);
				if (ImGui::Button("Import Section")) {
					char* importPath;

					if (NFD_OpenDialog(&importPath, NULL, 0, "") == NFD_OKAY) {
						BufferedSave savedFile;

						FILE* importedFile = fopen(importPath, "rb");

						fseek(importedFile, 0L, SEEK_END);
						int32_t len = ftell(importedFile);
						fseek(importedFile, 0L, SEEK_SET);

						savedFile.savedData = (char*)malloc(len);

						fread(savedFile.savedData, 1, len, importedFile);
						fclose(importedFile);
						savedFile.dataSize = len;
						savedFile.fileId = bundleFile.V26Bundle->fileInfoTable.fileInfoEntries[s].asset;
						savedFile.sect = bundleFile.V26Bundle->fileInfoTable.fileInfoEntries[s].sectionType;

						bundleSetup.AddToSaveBuffer(savedFile);
					}
				}
				ImGui::EndDisabled();
				ImGui::EndPopup();
			}
			ImGui::SameLine();
		}
	}

	ImGui::NewLine();

	ImGui::SeparatorText("Asset Type");

	switch (assetType) {
	case V31_Texture:

		// If we've loaded up a new file, refresh the display.
		if (activeXboxTex.refresh) {
			int idx = bundleFile.V26Bundle->GetMatchingFileInfoIdx(fileIdx, 1);
			char* dataSect = bundleFile.V26Bundle->getFileData(idx);

			activeXboxTex.ParseTextureHeader(dataSect + 0x20, false);

			free(dataSect);

			idx = bundleFile.V26Bundle->GetMatchingFileInfoIdx(fileIdx, 2);
			char* gpuSect = bundleFile.V26Bundle->getFileData(idx);

			ReadConkerLiveReloadedTexture(gpuSect);

			activeXboxTex.refresh = false;

			free(gpuSect);
		}

		if (ImGui::Button("Export Texture")) {
			char* outPath;
			char filePath[2048];

			if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
				memset(filePath, 0, 2048);

				sprintf(filePath, "%s\\%s.png", outPath, lbl);

				char* texData = (char*)malloc(bundleFile.V26Bundle->sectionEntries[1].size);

				if (texData == nullptr) {
					break;
				}

				memcpy(texData, bundleFile.V26Bundle->bundleData + bundleFile.V26Bundle->header.headerSize + bundleFile.V26Bundle->getOffsetOfSection(1), bundleFile.V26Bundle->sectionEntries[1].size);

				unsigned char* imgData = GetRawImageData_Base(texData, activeXboxTex.header.width, activeXboxTex.header.height, activeXboxTex.header.format);

				if (activeXboxTex.header.format == d3d8::D3DFMT_B8G8R8A8 || activeXboxTex.header.format == d3d8::D3DFMT_LIN_B8G8R8A8) {
					stbi__bgra_to_rgba(imgData, activeXboxTex.header.width, activeXboxTex.header.height, 4);
				}

				int32_t success = stbi_write_png(filePath, activeXboxTex.header.width, activeXboxTex.header.height, 4, imgData, activeXboxTex.header.width * 4);

				if (success != 0) {
					printf("Image has been successfully exported.\n");
				}
				else {
					printf("An error occured while trying to export the image.\n");
				}

				free(texData);
				free(imgData);
			}

		}

		ImGui::SeparatorText("Texture Info");
		ImGui::Text("Format: 0x%02X (%s)", activeXboxTex.header.format, d3d8::GetTextureFormatName(activeXboxTex.header.format));
		ImGui::Text("Width/Height: %d / %d", activeXboxTex.header.width, activeXboxTex.header.height);
		ImGui::SeparatorText("Texture View");

		if (tempTexInt != -1) {
			int32_t width = activeXboxTex.header.width;
			int32_t height = activeXboxTex.header.height;

			if (activeXboxTex.header.width > 128 || activeXboxTex.header.height > 128) {
				width = activeXboxTex.header.width / 2;
				height = activeXboxTex.header.height / 2;
			}

			if (activeXboxTex.header.width > 256 || activeXboxTex.header.height > 256) {
				width = activeXboxTex.header.width / 4;
				height = activeXboxTex.header.height / 4;
			}
			ImGui::Image(tempTexInt, ImVec2(width, height));
		}
		break;
	case V31_ConkerText:
	case V31_Text:
		if (ImGui::Button("Load Localization Text")) {
			char* activeSect = bundleFile.V26Bundle->getSectionData(0);

			SetupLoadingPromptWidget("Currently loading the loctext file. Please wait.");
			std::thread(&readLoctextFile, activeSect, 0).detach();
		}
		break;
	case V31_PDZPackage:
		break;
	case V31_KameoDB:
		if (fileId != -1) {
			char lbl[1024];
			char lblpath[1024];
			char* ptr = strrchr(activeKameoDBFile.fileTable.fileNames[fileId], '\\');
			if (ptr != NULL) {
				strcpy(lbl, ptr + 1);

				int32_t offs = ptr - activeKameoDBFile.fileTable.fileNames[fileId];
				strncpy_s(lblpath, 1024, activeKameoDBFile.fileTable.fileNames[fileId], offs);
			}
			else {
				strcpy(lbl, activeKameoDBFile.fileTable.fileNames[fileId]);
			}

			float pos = ImGui::GetCursorPosY();

			ImGui::Text("Filename: ");
			ImGui::SameLine(0, -0.25f);
			ImGui::SetCursorPosY(pos - 3);
			ImGui::InputText("##xxlbl", lbl, ImGuiInputTextFlags_ReadOnly);

			pos = ImGui::GetCursorPosY();

			ImGui::SetCursorPosY(pos + 3);
			ImGui::Text("Filepath: ");
			ImGui::SameLine(0, -0.25f);
			ImGui::SetCursorPosY(pos);
			ImGui::InputText("##xxlblpath", lblpath, ImGuiInputTextFlags_ReadOnly);

			pos = ImGui::GetCursorPosY();

			ImGui::SetCursorPosY(pos + 3);
			ImGui::Text("Aid Hash: ");
			ImGui::SameLine(0, -0.25f);
			ImGui::SetCursorPosY(pos);
			ImGui::InputScalar("##xxhash", ImGuiDataType_U32, &activeKameoDBFile.fileTable.hashEntries[fileId].hash, 0, 0, "%08X", ImGuiInputTextFlags_ReadOnly);
		}
		break;
	}
}

void displayActiveGhoulDemandProperty() {

	ImGui::Text("Asset Type: %02x (%s)", ghoulDemandFile.type, ghoulies_AssetArray[ghoulDemandFile.type]);

	ImGui::SeparatorText("File Options");

	int32_t idData = 0;

	ImGui::Text("Export Available Sections:");
	ImGui::SameLine();

	ImGui::PushID("export");

	ImGui::PushID("data");
	if (ImGui::Button(".data")) {
		char* activeSect = ghoulDemandFile.GetDataSection();

		char file[1024];
		memset(file, 0, 1024);

		strcat(file, "export.data");

		writeDataToFile("export", ".data", activeSect, ghoulDemandFile.dataSectSize);
	}
	ImGui::PopID();

	if (ghoulDemandFile.gpuSectSize != 0) {
		ImGui::PushID("gpu");
		for (int i = 0; i < ghoulDemandFile.gpuList.entryCount; i++) {
			ImGui::SameLine();
			char message[16] = { 0 };
			sprintf(message, ".gpu(%d)", i + 1);
			if (ImGui::Button(message)) {
				char* activeSect = ghoulDemandFile.GetGpuSection(i);

				char file[1024];
				memset(file, 0, 1024);

				strcat(file, "export.gpu");

				writeDataToFile("export", message, activeSect, ghoulDemandFile.gpuList.entries[i].size);
			}
		}
		ImGui::PopID();
	}

	ImGui::PopID();

	switch (ghoulDemandFile.type)
	{
	case ghoulDB_Texture:
		//Failsafe
		if (activeGhoulTex == nullptr) {
			activeGhoulTex = new TextureFile();
		}

		// If we've loaded up a new file, refresh the display.
		if (activeGhoulTex->refresh) {
			char* dataSect = (char*)malloc(ghoulDemandFile.dataSectSize);
			memcpy(dataSect, ghoulDemandFile.dataPtr + ghoulDemandFile.dataSectOffset, ghoulDemandFile.dataSectSize);

			activeGhoulTex->ParseTextureHeader(dataSect);

			char* gpuSect = (char*)malloc(16);
			memcpy(gpuSect, ghoulDemandFile.dataPtr + ghoulDemandFile.gpuSectOffset, 16);

			activeGhoulTex->ParseTextureEntries(gpuSect);

			free(dataSect);
			free(gpuSect);

			ReadGhoulDemandTexture();

			activeGhoulTex->refresh = false;
		}

		if (ImGui::Button("Export Current Frame")) {
			char* outPath;
			char filePath[2048];

			if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
				memset(filePath, 0, 2048);

				sprintf(filePath, "%s\\exported_image.png", outPath);

				char* texData = (char*)malloc(activeGhoulTex->header.chunkSize);
				memcpy(texData, ghoulDemandFile.dataPtr + ghoulDemandFile.gpuSectOffset + activeGhoulTex->gpuHeader.offset + (activeGhoulTex->header.chunkSize * activeGhoulTex->framePos), activeGhoulTex->header.chunkSize);

				unsigned char* imgData = GetRawImageData_Base(texData, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.format);

				if (activeGhoulTex->header.format == d3d8::D3DFMT_B8G8R8A8 || activeGhoulTex->header.format == d3d8::D3DFMT_LIN_B8G8R8A8) {
					stbi__bgra_to_rgba(imgData, activeGhoulTex->header.width, activeGhoulTex->header.height, 4);
				}
				if (activeGhoulTex->header.format == d3d8::D3DFMT_A8B8G8R8 || activeGhoulTex->header.format == d3d8::D3DFMT_LIN_A8B8G8R8) {
					stbi__abgr_to_rgba(imgData, activeGhoulTex->header.width, activeGhoulTex->header.height, 4);
				}

				int32_t success = stbi_write_png(filePath, activeGhoulTex->header.width, activeGhoulTex->header.height, 4, imgData, activeGhoulTex->header.width * 4);

				if (success != 0) {
					printf("Image has been successfully exported.\n");
				}
				else {
					printf("An error occured while trying to export the image.\n");
				}

				free(texData);
				free(imgData);
			}

		}

		if (activeGhoulTex->header.frameCount != 1) {
			ImGui::SameLine();
			ImGui::Text("OR");
			ImGui::SameLine();
			if (ImGui::Button("Export All Frames")) {
				char* outPath;
				char filePath[2048];

				if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
					for (int32_t i = 0; i < activeGhoulTex->header.frameCount; i++) {
						memset(filePath, 0, 128);
						sprintf(filePath, "%s/exported_image_%03d.png", outPath, i);

						char* texData = (char*)malloc(activeGhoulTex->header.chunkSize);
						memcpy(texData, ghoulDemandFile.dataPtr + ghoulDemandFile.gpuSectOffset + activeGhoulTex->gpuHeader.offset + (activeGhoulTex->header.chunkSize * i), activeGhoulTex->header.chunkSize);

						unsigned char* imgData = GetRawImageData_Base(texData, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.format);

						if (activeGhoulTex->header.format == d3d8::D3DFMT_B8G8R8A8 || activeGhoulTex->header.format == d3d8::D3DFMT_LIN_B8G8R8A8) {
							stbi__bgra_to_rgba(imgData, activeGhoulTex->header.width, activeGhoulTex->header.height, 4);
						}
						if (activeGhoulTex->header.format == d3d8::D3DFMT_A8B8G8R8 || activeGhoulTex->header.format == d3d8::D3DFMT_LIN_A8B8G8R8) {
							stbi__abgr_to_rgba(imgData, activeGhoulTex->header.width, activeGhoulTex->header.height, 4);
						}

						int32_t success = stbi_write_png(filePath, activeGhoulTex->header.width, activeGhoulTex->header.height, 4, imgData, activeGhoulTex->header.width * 4);

						if (success != 0) {
							printf("Image has been successfully exported.\n");
						}
						else {
							printf("An error occured while trying to export the image.\n");
						}

						free(texData);
						free(imgData);
					}
				}
			}
		}

		ImGui::SeparatorText("Texture Info");
		ImGui::Text("Format: %d", activeGhoulTex->header.format);
		ImGui::Text("Format: %d | W/H : %d / %d | Chunk Size: %d", activeGhoulTex->header.format, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.chunkSize);
		ImGui::Text("Frames Info: %d - %d FPS", activeGhoulTex->header.frameCount, activeGhoulTex->header.framerate);
		ImGui::SeparatorText("Texture View");

		if (activeGhoulTex->header.frameCount != 1) {
			if (ImGui::ArrowButton("texFrameDown", ImGuiDir_Left)) {
				if (activeGhoulTex->framePos > 0) {
					activeGhoulTex->framePos = activeGhoulTex->framePos - 1;
				}
				else {
					activeGhoulTex->framePos = activeGhoulTex->header.frameCount - 1;
				}

				ReadGhoulDemandTexture();
			}
		}

		if (activeGhoulTex->header.frameCount != 1) {
			ImGui::SameLine();
			ImGui::Text("Current Frame: %03d", activeGhoulTex->framePos + 1);
			ImGui::SameLine();
		}

		if (activeGhoulTex->header.frameCount != 1) {
			if (ImGui::ArrowButton("texFrameUp", ImGuiDir_Right)) {
				if (activeGhoulTex->framePos < activeGhoulTex->header.frameCount - 1) {
					activeGhoulTex->framePos = activeGhoulTex->framePos + 1;
				}
				else {
					activeGhoulTex->framePos = 0;
				}

				ReadGhoulDemandTexture();
			}
		}

		if (tempTexInt != -1) {
			int32_t width = activeGhoulTex->header.width;
			int32_t height = activeGhoulTex->header.height;

			if (activeGhoulTex->header.width > 128 || activeGhoulTex->header.height > 128) {
				width = width / 4;
				height = height / 4;
			}
			ImGui::Image(tempTexInt, ImVec2(width, height));
		}
		break;
	case ghoulDB_Loctext:
		if (ImGui::Button("Load Localization Text")) {
			char* dataSect = (char*)malloc(ghoulDemandFile.dataSectSize);
			memcpy(dataSect, ghoulDemandFile.dataPtr + ghoulDemandFile.dataSectOffset, ghoulDemandFile.dataSectSize);

			SetupLoadingPromptWidget("Currently loading the loctext file. Please wait.");
			std::thread(&readLoctextFile, dataSect, 0).detach();
			//getLoctextWindowParams()->activeLoctext->startEndianness = 0;
		}
		break;
	}
}

void displayActiveGhoulBundleProperty() {
	if (fileId == -1) return;

	char lbl[1024];
	char type[32];

	ImGui::SeparatorText("General File Properties");

	memset(lbl, 0, 1024);
	memset(type, 0, 32);

	char* ptr = strstr(ghoulBundleFile.fileEntries[fileId].fileName, "aid_");
	if (ptr != NULL) {
		strcpy(lbl, ptr);
		assetGetTypeFromString(lbl + 4, type);
	}
	else {
		strcpy(lbl, ghoulBundleFile.fileEntries[fileId].fileName);
	}

	float pos = ImGui::GetCursorPosY();

	ImGui::Text("Filename: ");
	ImGui::SameLine(0, -0.25f);
	ImGui::SetCursorPosY(pos - 3);
	ImGui::InputText("##xxlbl", ghoulBundleFile.fileEntries[fileId].fileName, 127, ImGuiInputTextFlags_CharsNoBlank);

	ImGui::Text("Asset Type: %d (%s)", ghoulBundleFile.fileEntries[fileId].type, type);

	std::time_t stamp = ghoulBundleFile.fileEntries[fileId].timestamp;
	//std::time_t time = std::time(&stamp);
	ImGui::Text("Timestamp: %d -> %s", ghoulBundleFile.fileEntries[fileId].timestamp, ctime(&stamp));

	//if (suffix != NULL) {
	//	ImGui::Text("Suffix: %s", suffix);
	//}
	ImGui::Text("Sections: ");
	ImGui::SameLine();

	ImGui::Text(".data");

	if (ghoulBundleFile.fileEntries[fileId].gpuSectAndListSize != 0) {
		ImGui::SameLine();
		ImGui::Text(".gpu");
	}

	ImGui::SeparatorText("File Options");

	ImGui::PushID("export");
	ImGui::Text("Export from Available Sections:");
	ImGui::SameLine();

	ImGui::PushID("data");
	if (ImGui::Button(".data")) {
		char* activeSect = ghoulBundleFile.GetFileData(fileId);

		writeDataToFile(lbl, ".data", activeSect, ghoulBundleFile.fileEntries[fileId].dataSectSize);
	}
	ImGui::PopID();

	// Check if we actually have any GPU data for the selected item. (Usually just textures)
	if (ghoulBundleFile.fileEntries[fileId].gpuSectAndListSize != 0) {
		ImGui::PushID("gpu");
		for (int i = 0; i < ghoulBundleFile.gpuList[fileId].entryCount; i++) {
			ImGui::SameLine();

			char buttonName[16];
			sprintf(buttonName, ".gpu(%d)", i + 1);
			if (ImGui::Button(buttonName)) {
				char* gpu = ghoulBundleFile.GetFileGPU(fileId, i);

				printf("Exporting GPU for file %s. Offset %d with size %d.\n", ghoulBundleFile.fileEntries[fileId].fileName, ghoulBundleFile.gpuList[fileId].offsets[i].offset, ghoulBundleFile.gpuList[fileId].offsets[i].size);
				writeDataToFile(lbl, buttonName, gpu, ghoulBundleFile.gpuList[fileId].offsets[i].size);

				free(gpu);
			}
		}
		ImGui::PopID();
	}
	ImGui::PopID();

	ImGui::PushID("import");
	ImGui::Text("Import to Available Sections:");
	ImGui::SameLine();

	ImGui::PushID("data");
	if (ImGui::Button(".data")) {
		char* importPath;

		if (NFD_OpenDialog(&importPath, NULL, 0, "") == NFD_OKAY) {
			FILE* importedFile = fopen(importPath, "rb");

			fseek(importedFile, 0L, SEEK_END);
			int32_t len = ftell(importedFile);
			fseek(importedFile, 0L, SEEK_SET);

			if (ghoulBundleFile.dirtyFiles[fileId].newDataSect != nullptr) {
				free(ghoulBundleFile.dirtyFiles[fileId].newDataSect);
				ghoulBundleFile.dirtyFiles[fileId].newDataSect = nullptr;
			}

			ghoulBundleFile.dirtyFiles[fileId].newDataSect = (char*)malloc(len);

			fread(ghoulBundleFile.dirtyFiles[fileId].newDataSect, 1, len, importedFile);
			fclose(importedFile);
			ghoulBundleFile.dirtyFiles[fileId].dataSize = len;
			ghoulBundleFile.fileEntries[fileId].timestamp = time(nullptr);
		}
	}
	ImGui::PopID();

	// Check if we actually have any GPU data for the selected item. (Usually just textures and models)
	if (ghoulBundleFile.fileEntries[fileId].gpuSectAndListSize != 0) {
		ImGui::PushID("gpu");
		for (int i = 0; i < ghoulBundleFile.gpuList[fileId].entryCount; i++) {
			ImGui::SameLine();

			char buttonName[16];
			sprintf(buttonName, ".gpu(%d)", i + 1);
			if (ImGui::Button(buttonName)) {
				char* importPath;

				if (NFD_OpenDialog(&importPath, NULL, 0, "") == NFD_OKAY) {
					FILE* importedFile = fopen(importPath, "rb");

					fseek(importedFile, 0L, SEEK_END);
					int32_t len = ftell(importedFile);
					fseek(importedFile, 0L, SEEK_SET);

					if (ghoulBundleFile.dirtyFiles[fileId].gpuSects[i].newData != nullptr) {
						free(ghoulBundleFile.dirtyFiles[fileId].gpuSects[i].newData);
						ghoulBundleFile.dirtyFiles[fileId].gpuSects[i].newData = nullptr;
					}
					ghoulBundleFile.dirtyFiles[fileId].gpuSects[i].newData = (char*)malloc(len);

					fread(ghoulBundleFile.dirtyFiles[fileId].gpuSects[i].newData, 1, len, importedFile);
					fclose(importedFile);
					ghoulBundleFile.dirtyFiles[fileId].gpuSects[i].gpuSize = len;
					ghoulBundleFile.fileEntries[fileId].timestamp = time(nullptr);
				}
			}
		}
		ImGui::PopID();
	}

	ImGui::PopID();


	switch (ghoulBundleFile.fileEntries[fileId].type)
	{
	case ghoulDB_Texture:
		//Failsafe
		if (activeGhoulTex == nullptr) {
			activeGhoulTex = new TextureFile();
		}

		// If we've loaded up a new file, refresh the display.
		if (activeGhoulTex->refresh) {
			ReadGhoulBundleTexture();
			activeGhoulTex->refresh = false;
		}

		if (ImGui::Button("Export Current Frame")) {
			char* outPath;
			char filePath[2048];

			if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
				memset(filePath, 0, 2048);

				sprintf(filePath, "%s\\%s.png", outPath, lbl);

				char* dataSect = ghoulBundleFile.GetFileData(fileId);

				activeGhoulTex->ParseTextureHeader(dataSect);

				free(dataSect);

				char* texData = (char*)malloc(activeGhoulTex->header.chunkSize);

				char* gpuSect = ghoulBundleFile.GetFileGPU(fileId, 0);

				memcpy(texData, gpuSect + (activeGhoulTex->header.chunkSize * activeGhoulTex->framePos), activeGhoulTex->header.chunkSize);

				unsigned char* imgData = GetRawImageData_Base(texData, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.format);

				if (activeGhoulTex->header.format == d3d8::D3DFMT_B8G8R8A8 || activeGhoulTex->header.format == d3d8::D3DFMT_LIN_B8G8R8A8) {
					stbi__bgra_to_rgba(imgData, activeGhoulTex->header.width, activeGhoulTex->header.height, 4);
				}

				int32_t success = stbi_write_png(filePath, activeGhoulTex->header.width, activeGhoulTex->header.height, 4, imgData, activeGhoulTex->header.width * 4);

				if (success != 0) {
					printf("Image has been successfully exported.\n");
				}
				else {
					printf("An error occured while trying to export the image.\n");
				}

				free(gpuSect);
				free(texData);
				free(imgData);
			}

		}

		if (activeGhoulTex->header.frameCount != 1) {
			ImGui::SameLine();
			ImGui::Text("OR");
			ImGui::SameLine();
			if (ImGui::Button("Export All Frames")) {
				char* outPath;
				char filePath[2048];

				if (NFD_PickFolderU8(&outPath, "fileName") == NFD_OKAY) {
					for (int32_t i = 0; i < activeGhoulTex->header.frameCount; i++) {
						memset(filePath, 0, 128);
						sprintf(filePath, "%s\\%s_%03d.png", outPath, lbl, i);

						char* dataSect = ghoulBundleFile.GetFileData(fileId);

						activeGhoulTex->ParseTextureHeader(dataSect);

						free(dataSect);

						char* texData = (char*)malloc(activeGhoulTex->header.chunkSize);

						char* gpuSect = ghoulBundleFile.GetFileGPUForTexture(fileId);

						memcpy(texData, gpuSect + (activeGhoulTex->header.chunkSize * i), activeGhoulTex->header.chunkSize);

						unsigned char* imgData = GetRawImageData_Base(texData, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.format);

						if (activeGhoulTex->header.format == d3d8::D3DFMT_B8G8R8A8 || activeGhoulTex->header.format == d3d8::D3DFMT_LIN_B8G8R8A8) {
							stbi__bgra_to_rgba(imgData, activeGhoulTex->header.width, activeGhoulTex->header.height, 4);
						}

						int32_t success = stbi_write_png(filePath, activeGhoulTex->header.width, activeGhoulTex->header.height, 4, imgData, activeGhoulTex->header.width * 4);

						if (success != 0) {
							printf("Image has been successfully exported.\n");
						}
						else {
							printf("An error occured while trying to export the image.\n");
						}

						free(gpuSect);
						free(texData);
						free(imgData);
					}
				}
			}
		}

		ImGui::SeparatorText("Texture Info");
		ImGui::Text("Format: %s (%d) | W/H : %d / %d | Chunk Size: %d", d3d8::GetTextureFormatName(activeGhoulTex->header.format), activeGhoulTex->header.format, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.chunkSize);
		ImGui::Text("Frames Info: %d - %d FPS", activeGhoulTex->header.frameCount, activeGhoulTex->header.framerate);
		ImGui::SeparatorText("Texture Preview");

		if (activeGhoulTex->header.frameCount != 1) {
			if (ImGui::ArrowButton("texFrameDown", ImGuiDir_Left)) {
				if (activeGhoulTex->framePos > 0) {
					activeGhoulTex->framePos = activeGhoulTex->framePos - 1;
				}
				else {
					activeGhoulTex->framePos = activeGhoulTex->header.frameCount - 1;
				}

				ReadGhoulBundleTexture();
			}
		}

		if (activeGhoulTex->header.frameCount != 1) {
			ImGui::SameLine();
			ImGui::Text("Current Frame: %03d", activeGhoulTex->framePos + 1);
			ImGui::SameLine();
		}

		if (activeGhoulTex->header.frameCount != 1) {
			if (ImGui::ArrowButton("texFrameUp", ImGuiDir_Right)) {
				if (activeGhoulTex->framePos < activeGhoulTex->header.frameCount - 1) {
					activeGhoulTex->framePos = activeGhoulTex->framePos + 1;
				}
				else {
					activeGhoulTex->framePos = 0;
				}

				ReadGhoulBundleTexture();
			}
		}

		if (tempTexInt != -1) {
			int32_t width = activeGhoulTex->header.width;
			int32_t height = activeGhoulTex->header.height;

			if (activeGhoulTex->header.width > 128 || activeGhoulTex->header.height > 128) {
				width = width / 4;
				height = height / 4;
			}
			ImGui::Image(tempTexInt, ImVec2(width, height));
		}
		break;
	}
}

void displayActiveRPKFileProperty() {
	if (fileId == -1) return;

	char lbl[1024];
	char type[32];

	ImGui::SeparatorText("General File Properties");

	memset(lbl, 0, 1024);
	memset(type, 0, 32);

	char* ptr = strrchr(rpkFile.fileEntries[fileId].fileName, '/');
	if (ptr != NULL) {
		strcpy(lbl, ptr + 1);
	}
	else {
		strcpy(lbl, rpkFile.fileEntries[fileId].fileName);
	}

	ImGui::Text("Filename:\t%s", lbl);
	ImGui::Text("File Offset in RPK:\t%d", rpkFile.fileEntries[fileId].dataOffs);
	ImGui::Text("File Size:\t%d", rpkFile.fileEntries[fileId].dataSize);
	ImGui::Text("UNK VAL 1:\t%d", rpkFile.fileEntries[fileId].unk2);
	ImGui::Text("UNK VAL 2:\t%d", rpkFile.fileEntries[fileId].unk4);
	//ImGui::Text("Asset Type: %d (%s)", ghoulBundleFile.fileEntries[fileId].type, type);

	if (rpkFile.fileEntries[fileId].dataSize != 0) {
		ImGui::SeparatorText("File Options");

		ImGui::PushID("export");
		if (ImGui::Button("Export File")) {
			char* activeSect = rpkFile.getFileData(fileId);

			writeDataToFile(lbl, "", activeSect, rpkFile.fileEntries[fileId].dataSize);
		}
		ImGui::PopID();
	}
}

void displayActiveStreamBundleFileProperty() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		const char* version = streamBundleFile.bundleFiles[imGuiWindowInfo.streamBundleSelectedBundle].bundleFile.versionString;
		if (strncmp(version, BUNDLEV26_VER, 16) == 0) {
			displayActiveBundleV26Property();
		}
		if (strncmp(version, BUNDLEV31_VER, 16) == 0) {
			displayActiveBundleV31Property();
		}
		if (strncmp(version, BUNDLEV36_VER, 16) == 0) {
			displayActiveBundleV36Property();
		}
		if (strncmp(version, BUNDLEV40_VER, 16) == 0) {
			displayActiveBundleV40Property();
		}
		return;
	}

	if (imGuiWindowInfo.streamBundleSelectedItem == -1) return;

	StreamFileEntry* fileEntry = &streamBundleFile.fileEntries[imGuiWindowInfo.streamBundleSelectedItem];
	StreamEntry* entry = &streamBundleFile.bundleFiles[imGuiWindowInfo.streamBundleSelectedItem];

	ImGui::SeparatorText("Streamed File Properties");
	ImGui::Text("Total Bundle Size: %d", fileEntry->assetSize);
	ImGui::Text("Aid Hash: %08x", fileEntry->assetId);

	if (entry->entryType == ENTRY_BUNDLE) {
		if (strncmp(entry->bundleFile.versionString, BUNDLEV36_VER, 16) == 0) {
			if (entry->bundleFile.V36Bundle->sectionTable.adbStringLen != 0) {
				char lbl[1024];

				char* ptr = strstr(entry->bundleFile.V36Bundle->sectionTable.adbString, "aid_");

				if (ptr != nullptr) {
					ImGui::Text("ADB: %s", ptr);
				}
				else {
					ImGui::Text("ADB: %s", entry->bundleFile.V36Bundle->sectionTable.adbString);
				}
			}
		}
		if (strncmp(entry->bundleFile.versionString, BUNDLEV40_VER, 16) == 0) {
			if (entry->bundleFile.V40Bundle->sectionTable.adbStringLen != 0) {
				char lbl[1024];

				char* ptr = strstr(entry->bundleFile.V40Bundle->sectionTable.adbString, "AMID_");

				if (ptr != nullptr) {
					ImGui::Text("ADB: %s", ptr);
				}
				else {
					ImGui::Text("ADB: %s", entry->bundleFile.V40Bundle->sectionTable.adbString);
				}
			}
		}
	}

	ImGui::SeparatorText("Streamed File Options");

	if (ImGui::Button("Export Data")) {
		char file[1024];
		memset(file, 0, 1024);

		switch (entry->entryType)
		{
		case ENTRY_DNBW:
			strcat(file, entry->waveBankFile.bankName);
			strcat(file, ".xwb");
			break;
		case ENTRY_BUNDLE:
			sprintf(file, "%08x", fileEntry->assetId);
			break;
		default:
			strcat(file, "lbl");
			break;
		}

		char* activeSect = 0;
		activeSect = streamBundleFile.getFileData(imGuiWindowInfo.streamBundleSelectedItem);

		writeDataToFile(file, "", activeSect, streamBundleFile.fileEntries[imGuiWindowInfo.streamBundleSelectedItem].assetSize);
	}

	if (ImGui::Button("Import Data")) {
		char* importPath;

		if (NFD_OpenDialog(&importPath, NULL, 0, "") == NFD_OKAY) {
			BufferedSave savedFile;

			FILE* importedFile = fopen(importPath, "rb");

			fseek(importedFile, 0L, SEEK_END);
			int32_t len = ftell(importedFile);
			fseek(importedFile, 0L, SEEK_SET);

			savedFile.savedData = (char*)malloc(len);

			fread(savedFile.savedData, 1, len, importedFile);
			fclose(importedFile);

			// Overwrite two ints on the DNBW header, as Nuts & Bolts expects them to be 0x2B & 0x2A.
			if (entry->entryType == ENTRY_DNBW) {
				uint32_t maj = flipEndian(0x2B);
				uint32_t min = flipEndian(0x2A);
				memcpy(savedFile.savedData + 4, &maj, 4);
				memcpy(savedFile.savedData + 8, &min, 4);
			}

			savedFile.dataSize = len;
			savedFile.fileId = imGuiWindowInfo.streamBundleSelectedItem;
			savedFile.sect = 0;

			bundleSetup.AddToSaveBuffer(savedFile);
		}
	}

	char lbl[1024];
	int32_t totalFileSize = 0;
	char* tStamp = { 0 };
	char* suffix = { 0 };
	memset(lbl, 0, 1024);

	if (fileIdx != -1) {
		ImGui::SeparatorText("General File Properties");

		if (streamBundleFile.bundleFiles[imGuiWindowInfo.streamBundleSelectedItem].entryType == ENTRY_BUNDLE) {
			BundleFile* entry = &streamBundleFile.bundleFiles[imGuiWindowInfo.streamBundleSelectedItem].bundleFile;
			if (strncmp(entry->versionString, BUNDLEV36_VER, 16) == 0) {
				char* ptr = strstr(entry->V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], "aid_");
				if (ptr != NULL) {
					strcpy(lbl, ptr);
				}
				else {
					strcpy(lbl, entry->V36Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1]);
				}
			}
			if (strncmp(entry->versionString, BUNDLEV40_VER, 16) == 0) {
				char* ptr = strstr(entry->V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1], "AMID_");
				if (ptr != NULL) {
					strcpy(lbl, ptr);
				}
				else {
					strcpy(lbl, entry->V40Bundle->sectionTable.fileLabelTable.fileLabels[fileIdx - 1]);
				}
			}

			if (strchr(lbl, ',') != NULL) {
				strtok(lbl, ",");

				tStamp = strtok(NULL, ",");
				suffix = strtok(NULL, ",");
			}

			ImGui::InputText("Filename", lbl, 1024, ImGuiInputTextFlags_ReadOnly);

			if (activeManifest != nullptr) {
				uint32_t fileHash = activeManifest->GetAidHash(fileId);

				if (fileHash != 0) {
					ImGui::Text("Aid Hash: ");
					ImGui::SameLine();
					ImGui::InputScalar("##xx", ImGuiDataType_U32, &fileHash, 0, 0, "%08X", ImGuiInputTextFlags_ReadOnly);
				}
			}

			if (tStamp != NULL) {
				std::time_t stamp = atol(tStamp);
				//std::time_t time = std::time(&stamp);
				ImGui::Text("Timestamp: %s -> %s", tStamp, ctime(&stamp));
			}

			if (suffix != NULL) {
				ImGui::Text("Suffix: %s", suffix);
			}

			ImGui::Text("Sections: ");
			ImGui::SameLine();

			int numSections = 0;
			SectionTable* sectionTable = nullptr;
			if (strncmp(entry->versionString, BUNDLEV36_VER, 16) == 0) {
				numSections = entry->V36Bundle->header.numSections;
				sectionTable = &entry->V36Bundle->sectionTable;
			}
			if (strncmp(entry->versionString, BUNDLEV40_VER, 16) == 0) {
				numSections = entry->V40Bundle->header.numSections;
				sectionTable = &entry->V40Bundle->sectionTable;
			}

			for (int32_t s = 0; s < numSections; s++) {
				if (sectionTable->fileInfos[s].asset == fileIdx) {
					totalFileSize = totalFileSize + sectionTable->fileInfos[s].size;
					char* label = sectionTable->sectionLabels[sectionTable->fileInfos[s].sectionType - 1].label;
					ImGui::Text("%s ", label);
					ImGui::SameLine();
				}
			}

			ImGui::NewLine();
			ImGui::Text("Total File Size: %d", totalFileSize);
		}
	}
}

void displayActivePinataDbBundleFileProperty() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		displayActiveBundleV36Property();
		return;
	}

	if (imGuiWindowInfo.streamBundleSelectedItem == -1) return;

	int32_t hashIdx = PinataDbBundleFile.precachedEntries[imGuiWindowInfo.streamBundleSelectedItem].hashIdx;
	int32_t indexIdx = PinataDbBundleFile.precachedEntries[imGuiWindowInfo.streamBundleSelectedItem].indexIdx;

	char lbl[1024];
	char type[32];

	ImGui::SeparatorText("General File Properties");

	memset(lbl, 0, 1024);
	memset(type, 0, 32);

	strcpy(lbl, PinataDbBundleFile.indexFile[indexIdx].filename);


	ImGui::Text("Filename:\t%s", lbl);

	std::time_t stamp = PinataDbBundleFile.indexFile[indexIdx].timestamp;
	//std::time_t time = std::time(&stamp);
	ImGui::Text("Timestamp: %d -> %s", PinataDbBundleFile.indexFile[indexIdx].timestamp, ctime(&stamp));

	ImGui::Text("Version: %.03f", PinataDbBundleFile.indexFile[indexIdx].version);

	ImGui::Text("File Offset:\t%d", PinataDbBundleFile.hashFile.offsetArray[hashIdx]);
	if (PinataDbBundleFile.isTiPIndexFile) {
		ImGui::Text("File Hash:\t%016I64x", PinataDbBundleFile.hashFile.hashArray[imGuiWindowInfo.streamBundleSelectedItem]);
	}
	else {
		ImGui::Text("File Hash:\t%08X", PinataDbBundleFile.hashFile.hashArray[imGuiWindowInfo.streamBundleSelectedItem]);
	}

	ImGui::SeparatorText("Streamed File Options");

	if (ImGui::Button("Export Bundle")) {
		char file[1024];
		memset(file, 0, 1024);

		char* activeSect = 0;
		int32_t fileSize = 0;
		activeSect = PinataDbBundleFile.getFileData(hashIdx, &fileSize);

		writeDataToFile(lbl, "", activeSect, fileSize);
	}
}

void displayActivePinataPKGFileProperty() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		displayActiveBundleV36Property();
		return;
	}

	if (imGuiWindowInfo.streamBundleSelectedItem == -1) return;

	char lbl[1024];
	char type[32];

	ImGui::SeparatorText("General File Properties");

	memset(lbl, 0, 1024);
	memset(type, 0, 32);

	strcpy(lbl, PinataPKGFile.caffEntries[imGuiWindowInfo.streamBundleSelectedItem].sectionTable.fileLabelTable.fileLabels[0]);


	ImGui::Text("Filename:\tBundle w/ ID %d", PinataPKGFile.entries[imGuiWindowInfo.streamBundleSelectedItem].id);

	ImGui::Text("File Offset:\t%d", PinataPKGFile.entries[imGuiWindowInfo.streamBundleSelectedItem].offset);

	ImGui::SeparatorText("Streamed File Options");

	if (ImGui::Button("Export Bundle")) {
		char file[1024];
		memset(file, 0, 1024);

		char* activeSect = 0;
		int32_t fileSize = 0;
		activeSect = PinataPKGFile.GetFileData(imGuiWindowInfo.streamBundleSelectedItem);

		writeDataToFile(lbl, "", activeSect, PinataPKGFile.entries[imGuiWindowInfo.streamBundleSelectedItem].size);
	}

	ImGui::SameLine();

	ImGui::Text("OR");

	ImGui::SameLine();

	if (ImGui::Button("Import Data")) {
		char* importPath;

		if (NFD_OpenDialog(&importPath, NULL, 0, "") == NFD_OKAY) {
			FILE* importedFile = fopen(importPath, "rb");

			if (importedFile != nullptr) {
				fseek(importedFile, 0L, SEEK_END);
				int32_t len = ftell(importedFile);
				fseek(importedFile, 0L, SEEK_SET);

				char* fileData = (char*)malloc(len);

				fread(fileData, 1, len, importedFile);
				fclose(importedFile);

				PinataPKGFile.entries[imGuiWindowInfo.streamBundleSelectedItem].size = len;

				int remain = (0xC + (PinataPKGFile.header.entryCount * 0xC)) % 2048;
				int paddSize = 2048 - remain;

				int offs = (0xC + (PinataPKGFile.header.entryCount * 0xC)) + paddSize;

				for (int i = 0; i < PinataPKGFile.header.entryCount; i++) {
					PinataPKGFile.entries[i].offset = offs;
					remain = (PinataPKGFile.entries[i].size) % 2048;
					paddSize = 2048 - remain;

					offs += PinataPKGFile.entries[i].size + paddSize;
				}

				PinataPKGFile.caffEntries[imGuiWindowInfo.streamBundleSelectedItem].readBundleFileV0036(fileData);
				PinataPKGFile.caffEntries[imGuiWindowInfo.streamBundleSelectedItem].isDirty = true;
			}
		}
	}
}
#pragma endregion

#pragma region File List
void displayAvailableFilesList(float barHeight) {
	int32_t width;
	int32_t height;
	glfwGetWindowSize(window, &width, &height);
	ImGui::SetNextWindowPos(ImVec2(width / 2.5, barHeight));
	ImGui::SetNextWindowSize(ImVec2(width / 1.665, height - barHeight));

	if (ImGui::Begin("Bundle File List", 0, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus)) {
		if (ImGui::BeginTable("File List", 1)) {
			ImGui::TableSetupColumn("File Name");
			ImGui::TableHeadersRow();
			switch (fileType)
			{
			case NONE:break;
			case BUNDLEV36: fillBundleV36FileList(); break;
			case BUNDLEV40: fillBundleV40FileList(); break;
			case STREAMEDBUNDLE: fillStreamBundleFileList(); break;
			case BUNDLEV31: {
				if (activeKameoDBFile.isLoaded) {
					fillKameoDBFileList();
				}
				else {
					fillBundleV31FileList(); 
				}
			}
			break;
			case BUNDLEV26: fillBundleV26FileList(); break;
			case GHOUL_BUNDLE: fillGhouliesBundleFileList(); break;
			case PINATA_DBBUNDLE: fillPinataDbBundleFileList(); break;
			case PINATA_PKG: fillPinataPKGFileList(); break;
			case RR_RPK: fillRPKFileList(); break;
			case FOLDER_GROUP: fillFolderGroupList(); break;
			}
			ImGui::EndTable();
		}
		ImGui::End();
	}
}

void fillBundleV36FileList() {
	// Setup the local parameters needed.
	char lbl[1024];
	char type[32];
	char domain[32];
	char subtype[32];

	for (int32_t i = 0; i < bundleFile.V36Bundle->header.numAssets; i++) {
		memset(lbl, 0, 1024);
		memset(type, 0, 32);
		memset(domain, 0, 32);
		memset(subtype, 0, 32);

		// Check if the entry label we're reading contains "aid_".
		char* ptr = strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[i], "aid_");
		if (ptr != NULL) {
			// If so, copy the contents from the location of that and fetch the asset type.
			strcpy(lbl, ptr);

			assetGetTypeFromString(lbl + 4, type);

			assetGetTypeFromString(lbl + 4 + (strlen(type) + 1), domain);

			if (strcmp(type, "misc") == 0 || strcmp(type, "objparams") == 0 || strcmp(type, "statetable") == 0) {
				assetGetTypeFromString(lbl + 4 + (strlen(type) + 1) + (strlen(domain) + 1), subtype);
			}
			else {
			}
		}
		else {
			// Else, just copy the contents of the label to the dest.
			strcpy(lbl, bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[i]);
		}

		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
				continue;
			}
		}

		if (imGuiWindowInfo.aidSearch != 0) {
			if (activeManifest) {
				if (activeManifest->GetAidHash(i) != imGuiWindowInfo.aidSearch) {
					continue;
				}
			}

			if (!activeManifest) {
				if (bundleFile.V36Bundle->hashTable[i] != imGuiWindowInfo.aidSearch) {
					continue;
				}
			}
		}

		ImGui::PushID(i);
		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		// Most entries will contain a timestamp and presumably a version number, separated by "," characters.
		if (strchr(lbl, ',') != NULL) {
			strtok(lbl, ",");
		}

		//All (properly named) texture files end with "\default.rtx". Filter that out as well.
		if (strcmp(type, "texture") == 0) {
			strtok(lbl, "\\");
		}

		GLuint img = 0;

		// Display Challenge Icon
		if (strcmp(type, "challenge") == 0) {
			img = RC_PNG_CHALICON;
		}

		// Display Animation Icon
		if (strcmp(type, "anim") == 0) {
			img = RC_PNG_ANIMICON;
		}

		// Display Vehicle Icon
		if (strcmp(type, "vehicle") == 0) {
			img = RC_PNG_VEHICON;
		}

		// Display Havok Icon
		if (strcmp(type, "havok") == 0) {
			img = RC_PNG_HAVOKICON;
		}

		// Check if the item we're passing in is a misc type.
		if (strcmp(type, "misc") == 0) {
			// Display Audio Icon
			if (strcmp(subtype, "audio") == 0 || strcmp(subtype, "challengesfx") == 0 || strcmp(subtype, "frontendsfx") == 0) {
				img = RC_PNG_AUDIOICON;
			}

			// Display List Icon
			if (strcmp(subtype, "gameassetref") == 0) {
				img = RC_PNG_LISTICON;
			}
		}

		// Check if the item we're passing in is an objparam type.
		if (strcmp(type, "objparams") == 0) {
			// Display Vehicle Block Icon
			if (strcmp(subtype, "vehicleblock") == 0) {
				img = RC_PNG_VEHBLOCKICON;
			}
		}

		if (img != 0) {
			float main_scale = ImGui_ImplGlfw_GetContentScaleForWindow(window);
			ImGui::Image(img, ImVec2(26 * main_scale, 26 * main_scale));
			ImGui::SameLine();
			ImGui::SetCursorPosY(ImGui::GetCursorPosY() + ((13 * main_scale) - ImGui::CalcTextSize(lbl, NULL, false, -1.f).y / 2));
		}

		if (ImGui::Selectable(lbl, fileId == i)) {
			if (fileId == i) {
				fileId = -1;
				fileIdx = -1;
			}
			else {
				if (type[0] != '\0') {
					assetType = GetAssetIDFromType(type);
				}
				else {
					int idx = bundleFile.V36Bundle->GetMatchingFileInfoIdx(i + 1, 1);
					char* data = bundleFile.V36Bundle->getFileData(idx);
					if (data != nullptr) {
						strncpy(type, data, 31);
					}
					assetType = GetAssetIDFromType(type);
				}

				if (assetType == 1 && activeTex != nullptr) {
					//activeTex->framePos = 0;
					activeTex->refresh = true;
					delete(activeTex);
					activeTex = new Texture();
				}
				
				if (strcmp(lbl, "manifest") == 0) {
					assetType = 86;
				}

				if (strstr(lbl, "UberRoot") != 0) {
					assetType = assetGetTypeIDFromPath(lbl);
				}

				fileId = i;
				fileIdx = i + 1;
			}
		}

		ImGui::PopID();
	}
}

void fillBundleV40FileList() {
	// Setup the local parameters needed.
	char lbl[1024];
	char type[32];

	for (int32_t i = 0; i < bundleFile.V40Bundle->header.numAssets; i++) {
		ImGui::PushID(i);
		memset(lbl, 0, 1024);
		memset(type, 0, 32);

		// Check if the entry label we're reading contains "aid_".
		char* ptr = strstr(bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[i], "AMID_BRS");
		if (ptr != nullptr) {
			strcpy(lbl, ptr);
			assetGetTypeFromString(lbl + 9, type);
		}
		if (ptr == nullptr) {
			ptr = strstr(bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[i], "aid_");
		}

		if (ptr != nullptr) {
			strcpy(lbl, ptr);
			assetGetTypeFromString(lbl + 4, type);
		}
		else {
			strcpy(lbl, bundleFile.V40Bundle->sectionTable.fileLabelTable.fileLabels[i]);
		}

		if (strlen(imGuiWindowInfo.search) != 0) {
			bool hasBeenFound = false;
			if (strstr(lbl, imGuiWindowInfo.search) != nullptr) {
				hasBeenFound = true;
			}
			if (activeManifest) {
				if (flipEndian(activeManifest->GetAidHash(i)) == assetIdGetHash_Typed(imGuiWindowInfo.search)) {
					hasBeenFound = true;
				}
			}

			if (!hasBeenFound) {
				ImGui::PopID();
				continue;
			}
		}

		if (imGuiWindowInfo.aidSearch != 0) {
			if (activeManifest) {
				if (activeManifest->GetAidHash(i) != imGuiWindowInfo.aidSearch) {
					ImGui::PopID();
					continue;
				}
			}
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		if (ImGui::Selectable(lbl, fileIdx == i + 1)) {
			if (fileIdx == i + 1) {
				fileId = -1;
				fileIdx = -1;
			}
			else {
				if (type[0] != '\0') {
					assetType = GetAssetIDFromType_KinectSports(type);
				}
				else if (activeManifest && activeManifest->GetAidHash(i) != 0) {
					assetType = (activeManifest->GetAidHash(i) >> 24) & 0xFF;
				}
				else {
					int sectId = bundleFile.V40Bundle->GetSectIdFromName(".data"); // KS features .manifest so we need this.
					int idx = bundleFile.V40Bundle->GetMatchingFileInfoIdx(i + 1, sectId + 1);
					char* data = bundleFile.V40Bundle->getFileData(idx);
					if (data != nullptr) {
						strncpy(type, data, 31);
					}
					assetType = GetAssetIDFromType_KinectSports(type);
				}

				if (assetType == 1 && activeTex != nullptr) {
					//activeTex->framePos = 0;
					delete(activeTex);
					activeTex = new Texture();
				}
				if (strcmp(lbl, "manifest") == 0) {
					assetType = 86;
				}

				fileId = i;
				fileIdx = i + 1;
			}
		}

		ImGui::PopID();
	}
}

void fillKameoDBFileList() {
	// Setup the local parameters needed.
	char lbl[1024];
	char type[32];

	for (int32_t i = 0; i < bundleFile.V31Bundle->header.numAssets; i++) {
		ImGui::PushID(i);
		memset(lbl, 0, 1024);
		memset(type, 0, 32);

		// Check if the entry label we're reading contains "aid_".
		if (i < bundleFile.V31Bundle->fileInfoTable.debugTable.sizeOfStringTable) {
			strcpy(lbl, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i]);
		}
		else if (i - 3 >= 0 && i - 3 < activeKameoDBFile.fileTable.header.entryCount) {
			sprintf(lbl, activeKameoDBFile.fileTable.fileNames[i - 3]);
		}
		else {
			sprintf(lbl, "File %d", i);
		}

		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
				ImGui::PopID();
				continue;
			}
		}

		if (imGuiWindowInfo.aidSearch != 0) {
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		if (ImGui::Selectable(lbl, fileId == i)) {
			if (fileId == i) {
				fileId = -1;
				fileIdx = -1;
				activeXboxTex.refresh = true;
			}
			else {
				fileId = i;
				fileIdx = i + 1;
				activeXboxTex.refresh = true;
			}
		}

		ImGui::PopID();
	}
}

void fillBundleV31FileList() {
	// Setup the local parameters needed.
	char lbl[1024];
	char type[32];
	char domain[32];
	char subtype[32];

	for (int32_t i = 0; i < bundleFile.V31Bundle->header.numAssets; i++) {
		ImGui::PushID(i);
		memset(lbl, 0, 1024);
		memset(type, 0, 32);
		memset(domain, 0, 32);
		memset(subtype, 0, 32);

		// Check if the entry label we're reading contains "aid_".
		if (i < bundleFile.V31Bundle->fileInfoTable.debugTable.sizeOfStringTable) {
			strcpy(lbl, bundleFile.V31Bundle->fileInfoTable.debugTable.fileNames[i]);
		}
		else {
			sprintf(lbl, "File %d", i);
		}

		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
				ImGui::PopID();
				continue;
			}
		}

		if (imGuiWindowInfo.aidSearch != 0) {
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		if (ImGui::Selectable(lbl, fileId == i)) {
			if (fileId == i) {
				fileId = -1;
				fileIdx = -1;
			}
			else {
				int idx = bundleFile.V31Bundle->GetMatchingFileInfoIdx(i + 1, 1);
				char* data = bundleFile.V31Bundle->getFileData(idx);

				assetType = V31_Unknown;
				if (data != nullptr) {
					char* base = new char[0x10];

					strcpy_s(base, 0x10, data);

					if (strcmp(base, "darkpackage") == 0) {
						assetType = V31_PDZPackage;
					}

					if (strcmp(base, "texture") == 0) {
						assetType = V31_Texture;
					}

					if (strcmp(base, "text") == 0) {
						assetType = V31_Text;
					}

					if (assetType == V31_Texture) {
						activeXboxTex.refresh = true;
					}
				}

				fileId = i;
				fileIdx = i + 1;
			}
		}

		ImGui::PopID();
	}
}

void fillBundleV26FileList() {
	// Setup the local parameters needed.
	char lbl[1024];
	char type[32];
	char domain[32];
	char subtype[32];

	for (int32_t i = 0; i < bundleFile.V26Bundle->header.numOfFiles; i++) {
		ImGui::PushID(i);
		memset(lbl, 0, 1024);
		memset(type, 0, 32);
		memset(domain, 0, 32);
		memset(subtype, 0, 32);

		// Check if the entry label we're reading contains "aid_".
		if (bundleFile.V26Bundle->fileInfoTable.debugTable.sizeOfStringTable != 0) {
			strcpy(lbl, bundleFile.V26Bundle->fileInfoTable.debugTable.fileNames[i]);
		}
		else {
			sprintf(lbl, "File %d", i);
		}

		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
				ImGui::PopID();
				continue;
			}
		}

		if (imGuiWindowInfo.aidSearch != 0) {
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		if (ImGui::Selectable(lbl, fileId == i)) {
			if (fileId == i) {
				fileId = -1;
				fileIdx = -1;
			}
			else {
				int idx = bundleFile.V26Bundle->GetMatchingFileInfoIdx(i + 1, 1);
				char* data = bundleFile.V26Bundle->getFileData(idx);

				assetType = V31_Unknown;
				if (data != nullptr) {
					char* base = new char[0x20];

					strcpy_s(base, 0x20, data);

					if (strcmp(base, "darkpackage") == 0) {
						assetType = V31_PDZPackage;
					}

					if (strcmp(base, "kameoDatabase") == 0) {
						assetType = V31_KameoDB;
					}

					if (strcmp(base, "texture") == 0) {
						assetType = V31_Texture;
					}

					if (strcmp(base, "text") == 0) {
						assetType = V31_Text;
					}

					if (assetType == V31_Texture) {
						activeXboxTex.refresh = true;
					}
				}

				fileId = i;
				fileIdx = i + 1;
			}
		}

		ImGui::PopID();
	}
}

void fillStreamBundleFileList() {

	// If we have a bundle selected, display the regular bundle file list with a top back to the stream bundle contents
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		const char* version = streamBundleFile.bundleFiles[imGuiWindowInfo.streamBundleSelectedBundle].bundleFile.GetVersionHeader();
		if (ImGui::ArrowButton("backToStreamBundle", ImGuiDir_Left)) {
			imGuiWindowInfo.streamBundleSelectedItem = -1;
			imGuiWindowInfo.streamBundleSelectedBundle = -1;
			if (strncmp(version, BUNDLEV26_VER, 16) == 0) {
				if (bundleFile.V26Bundle != nullptr)
					bundleFile.V26Bundle = nullptr;
			}
			if (strncmp(version, BUNDLEV31_VER, 16) == 0) {
				if (bundleFile.V31Bundle != nullptr)
					bundleFile.V31Bundle = nullptr;
			}
			if (strncmp(version, BUNDLEV36_VER, 16) == 0) {
				if (bundleFile.V36Bundle != nullptr)
					bundleFile.V36Bundle = nullptr;
			}
			if (strncmp(version, BUNDLEV40_VER, 16) == 0) {
				if (bundleFile.V40Bundle != nullptr)
					bundleFile.V40Bundle = nullptr;
			}
			fileIdx = -1;
			fileId = -1;
			return;
		}
		ImGui::SameLine();
		ImGui::Text("Back to Streamed Bundle File List");
		ImGui::Separator();
		if (strncmp(version, BUNDLEV26_VER, 16) == 0) {
			fillBundleV26FileList();
		}
		if (strncmp(version, BUNDLEV31_VER, 16) == 0) {
			fillBundleV31FileList();
		}
		if (strncmp(version, BUNDLEV36_VER, 16) == 0) {
			fillBundleV36FileList();
		}
		if (strncmp(version, BUNDLEV40_VER, 16) == 0) {
			fillBundleV40FileList();
		}
		return;
	}

	for (int32_t i = 0; i < streamBundleFile.header.numEntries; i++) {
		char* ptr = 0;

		if (imGuiWindowInfo.aidSearch != 0) {
			if (streamBundleFile.fileEntries[i].assetId != imGuiWindowInfo.aidSearch) {
				continue;
			}
		}

		switch (streamBundleFile.bundleFiles[i].entryType)
		{
		case ENTRY_BUNDLE: {
			ImGui::PushID(i);
			char lbl[1024];
			char type[32];
			memset(lbl, 0, 1024);
			memset(type, 0, 32);

			BundleFile* entry = &streamBundleFile.bundleFiles[i].bundleFile;
			if (strncmp(entry->versionString, BUNDLEV26_VER, 16) == 0) {
				ptr = strstr(entry->V26Bundle->fileInfoTable.debugTable.fileNames[0], "aid_");
			}
			if (strncmp(entry->versionString, BUNDLEV31_VER, 16) == 0) {
				ptr = strstr(entry->V31Bundle->fileInfoTable.debugTable.fileNames[0], "aid_");
			}
			if (strncmp(entry->versionString, BUNDLEV36_VER, 16) == 0) {
				int fileCount = entry->V36Bundle->header.numAssets;
				ptr = strstr(entry->V36Bundle->sectionTable.fileLabelTable.fileLabels[fileCount - 1], "aid_");
			}
			if (strncmp(entry->versionString, BUNDLEV40_VER, 16) == 0) {
				int fileCount = entry->V40Bundle->header.numAssets;
				ptr = strstr(entry->V40Bundle->sectionTable.fileLabelTable.fileLabels[fileCount - 1], "AMID_");
			}
			if (ptr != NULL) {
				// If so, copy the contents from the location of that and fetch the asset type.
				strcpy(lbl, ptr);

				assetGetTypeFromString(lbl + 4, type);
			}
			else {
				if (strncmp(entry->versionString, BUNDLEV26_VER, 16) == 0) {
					strcpy(lbl, entry->V26Bundle->fileInfoTable.debugTable.fileNames[0]);
				}
				if (strncmp(entry->versionString, BUNDLEV31_VER, 16) == 0) {
					strcpy(lbl, entry->V31Bundle->fileInfoTable.debugTable.fileNames[0]);
				}
				if (strncmp(entry->versionString, BUNDLEV36_VER, 16) == 0) {
					int pos = entry->V36Bundle->sectionTable.fileLabelTable.fileLabels[0][0] != '\0' ? 0 : 1;
					strcpy(lbl, entry->V36Bundle->sectionTable.fileLabelTable.fileLabels[pos]);
				}
				if (strncmp(entry->versionString, BUNDLEV40_VER, 16) == 0) {
					int pos = entry->V40Bundle->sectionTable.fileLabelTable.fileLabels[0][0] != '\0' ? 0 : 1;
					strcpy(lbl, entry->V40Bundle->sectionTable.fileLabelTable.fileLabels[pos]);
				}
			}

			if (strlen(imGuiWindowInfo.search) != 0) {
				if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
					ImGui::PopID();
					continue;
				}
			}

			// Most entries will contain a timestamp and presumably a version number, separated by "," characters.
			if (strchr(lbl, ',') != NULL) {
				strtok(lbl, ",");
			}

			//All (properly named) texture files end with "\default.rtx". Filter that out as well.
			if (strcmp(type, "texture") == 0) {
				strtok(lbl, "\\");
			}

			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);

			if (ImGui::Selectable(lbl, i == imGuiWindowInfo.streamBundleSelectedItem, ImGuiSelectableFlags_AllowDoubleClick)) {
				// If we double click, assign the relevant bundle.
				if (ImGui::IsMouseDoubleClicked(0)) {
					imGuiWindowInfo.streamBundleSelectedBundle = i;
					activeXboxTex.refresh = true;
					if (strncmp(entry->versionString, BUNDLEV26_VER, 16) == 0) {
						bundleFile.V26Bundle = entry->V26Bundle;
					}
					if (strncmp(entry->versionString, BUNDLEV31_VER, 16) == 0) {
						bundleFile.V31Bundle = entry->V31Bundle;
					}
					if (strncmp(entry->versionString, BUNDLEV36_VER, 16) == 0) {
						bundleFile.V36Bundle = entry->V36Bundle;
					}
					if (strncmp(entry->versionString, BUNDLEV40_VER, 16) == 0) {
						bundleFile.V40Bundle = entry->V40Bundle;
					}
				}
				else {
					if (imGuiWindowInfo.streamBundleSelectedItem == i) {
						imGuiWindowInfo.streamBundleSelectedItem = -1;
					}
					else {
						imGuiWindowInfo.streamBundleSelectedItem = i;
					}
				}
			}
			ImGui::PopID();
			}
			break;
		case ENTRY_DNBW: {
			ImGui::PushID(i);
			char bnkLbl[0x50];
			memset(bnkLbl, 0, 0x50);

			strcpy(bnkLbl, "aid_xwavebank_banjox_"); // Nuts & Bolts is the only game (that I know of) to store audio in its streambundle.
			for (char& x : streamBundleFile.bundleFiles[i].waveBankFile.bankName)
			{
				sprintf(bnkLbl, "%s%c", bnkLbl, tolower(x));
			}

			if (strlen(imGuiWindowInfo.search) != 0) {
				if (strstr(bnkLbl, imGuiWindowInfo.search) == NULL) {
					ImGui::PopID();
					continue;
				}
			}

			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);

			if (ImGui::Selectable(bnkLbl, i == imGuiWindowInfo.streamBundleSelectedItem)) {
				if (imGuiWindowInfo.streamBundleSelectedItem == i) {
					imGuiWindowInfo.streamBundleSelectedItem = -1;
				}
				else {
					imGuiWindowInfo.streamBundleSelectedItem = i;
				}
			}
			ImGui::PopID();
			}
			break;
		}
	}
}

void fillGhouliesBundleFileList() {
	// Setup the local parameters needed.
	char lbl[1024];
	char type[32];
	char domain[32];
	char subtype[32];

	for (int32_t i = 0; i < ghoulBundleFile.entryCount; i++) {
		memset(lbl, 0, 1024);
		memset(type, 0, 32);

		// Check if the entry label we're reading contains "aid_".
		char* ptr = strstr(ghoulBundleFile.fileEntries[i].fileName, "aid_");
		if (ptr != NULL) {
			// If so, copy the contents from the location of that and fetch the asset type.
			strcpy(lbl, ptr);

			assetGetTypeFromString(lbl + 4, type);
		}
		else {
			// Else, just copy the contents of the label to the dest.
			strcpy(lbl, ghoulBundleFile.fileEntries[i].fileName);
		}

		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
				continue;
			}
		}

		ImGui::PushID(i);

		//All (properly named) texture files end with "\default.rtx". Filter that out as well.
		if (strcmp(type, "texture") == 0) {
			strtok(lbl, "\\");
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		if (ImGui::Selectable(lbl, fileIdx == i + 1)) {
			if (fileIdx == i + 1) {
				fileId = -1;
				fileIdx = -1;
			}
			else {
				if (ghoulBundleFile.fileEntries[i].type == 1) {
					if (activeGhoulTex != nullptr) {
						activeGhoulTex->framePos = 0;
						activeGhoulTex->refresh = true;
					}
				}
				fileId = i;
				fileIdx = i + 1;
			}
		}

		ImGui::PopID();
	}
}

void fillRPKFileList() {
	for (int32_t i = 0; i < rpkFile.fileCount; i++) {
		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(rpkFile.fileEntries[i].fileName, imGuiWindowInfo.search) == NULL) {
				continue;
			}
		}

		ImGui::PushID(i);

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		if (ImGui::Selectable(rpkFile.fileEntries[i].fileName, fileId == i)) {
			if (fileId == i) {
				fileId = -1;
				fileIdx = -1;
			}
			else {
				fileId = i;
				fileIdx = i + 1;
			}
		}

		ImGui::PopID();
	}
}

void fillPinataDbBundleFileList() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		if (ImGui::ArrowButton("backToStreamBundle", ImGuiDir_Left)) {
			imGuiWindowInfo.streamBundleSelectedItem = -1;
			imGuiWindowInfo.streamBundleSelectedBundle = -1;
			if (bundleFile.V36Bundle != nullptr)
				delete(bundleFile.V36Bundle);
				bundleFile.V36Bundle = nullptr;
			fileIdx = -1;
			return;
		}
		ImGui::SameLine();
		ImGui::Text("Back to DB Bundle File List");
		ImGui::Separator();
		fillBundleV36FileList();
		return;
	}

	// Setup the local parameters needed.
	char lbl[256];

	for (int32_t i = 0; i < PinataDbBundleFile.hashFile.fileCount; i++) {
		memset(lbl, 0, 256);

		// Check if the entry label we're reading contains "aid_".
		int32_t idx = PinataDbBundleFile.precachedEntries[i].indexIdx;
		if (idx != -1) {
			strncpy(lbl, PinataDbBundleFile.indexFile[idx].filename, 255);
		}

		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
				continue;
			}
		}

		if (idx == -1) {
			continue;
		};

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		// Most entries will contain a timestamp and presumably a version number, separated by "," characters.
		if (strchr(lbl, ' ') != NULL) {
			strtok(lbl, " ");
		}

		if (ImGui::Selectable(lbl, imGuiWindowInfo.streamBundleSelectedItem == i, ImGuiSelectableFlags_AllowDoubleClick)) {
			if (ImGui::IsMouseDoubleClicked(0)) {
				imGuiWindowInfo.streamBundleSelectedBundle = i + 1;
				if (bundleFile.V36Bundle == nullptr) {
					bundleFile.V36Bundle = new BundleV36();
				}
				PinataDbBundleFile.precachedEntries[i].indexIdx;
				char* fileData = PinataDbBundleFile.getFileData(PinataDbBundleFile.precachedEntries[i].hashIdx, nullptr);
				bundleFile.V36Bundle->readBundleFileV0036(fileData);
			}
			if (imGuiWindowInfo.streamBundleSelectedItem == i) {
				imGuiWindowInfo.streamBundleSelectedItem = -1;
			}
			else {
				imGuiWindowInfo.streamBundleSelectedItem = i;
			}
		}
	}
}

void fillPinataPKGFileList() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		if (ImGui::ArrowButton("backToStreamBundle", ImGuiDir_Left)) {
			imGuiWindowInfo.streamBundleSelectedItem = -1;
			imGuiWindowInfo.streamBundleSelectedBundle = -1;
			if (bundleFile.V36Bundle != nullptr)
				bundleFile.V36Bundle = nullptr;
			fileIdx = -1;
			return;
		}
		ImGui::SameLine();
		ImGui::Text("Back to PKG File List");
		ImGui::Text("Currently Browsing Bundle %d", PinataPKGFile.entries[imGuiWindowInfo.streamBundleSelectedBundle - 1].id);
		ImGui::Separator();
		fillBundleV36FileList();
		return;
	}

	// Setup the local parameters needed.
	char lbl[1024];

	for (int32_t i = 0; i < PinataPKGFile.header.entryCount; i++) {
		ImGui::PushID(i);
		memset(lbl, 0, 1024);

		sprintf(lbl, "Bundle w/ ID %d", PinataPKGFile.entries[i].id);


		if (strlen(imGuiWindowInfo.search) != 0) {
			if (strstr(lbl, imGuiWindowInfo.search) == NULL) {
				ImGui::PopID();
				continue;
			}
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);

		if (ImGui::Selectable(lbl, imGuiWindowInfo.streamBundleSelectedItem == i, ImGuiSelectableFlags_AllowDoubleClick)) {
			if (ImGui::IsMouseDoubleClicked(0)) {
				imGuiWindowInfo.streamBundleSelectedBundle = i + 1;
				bundleFile.V36Bundle = &PinataPKGFile.caffEntries[i];
			}
			if (imGuiWindowInfo.streamBundleSelectedItem == i) {
				imGuiWindowInfo.streamBundleSelectedItem = -1;
			}
			else {
				imGuiWindowInfo.streamBundleSelectedItem = i;
			}
		}

		ImGui::PopID();
	}
}

void fillFolderGroupList() {
	if (imGuiWindowInfo.streamBundleSelectedBundle != -1) {
		if (ImGui::ArrowButton("backToStreamBundle", ImGuiDir_Left)) {
			disposeAndCloseDataForFolderFile();
			return;
		}
		ImGui::SameLine();
		ImGui::Text("Back to Folder Group List");
		ImGui::Separator();
		switch (folderFile.currentType) {
		case BUNDLEV26: {
			fillBundleV26FileList();
		}
		break;
		case BUNDLEV31: {
			fillBundleV31FileList();
		}
		break;
		case BUNDLEV36: {
			fillBundleV36FileList();
		}
		break;
		case BUNDLEV40: {
			fillBundleV40FileList();
		}
		break;
		case GHOUL_BUNDLE: {
			fillGhouliesBundleFileList();
		}
		break;
		case PINATA_PKG: {
			fillPinataPKGFileList();
		}
		break;
		case RR_RPK: {
			fillRPKFileList();
		}
		break;
		}
		return;
	}

	ImGui::Checkbox("Show Unrecognised Files", &folderFile.showInvalidFiles);

	// Setup the local parameters needed.
	char lbl[1024];

	for (int32_t i = 0; i < folderFile.fileCount; i++) {
		if (folderFile.fileTypes[i] == NONE && !folderFile.showInvalidFiles) continue;

		memset(lbl, 0, 1024);
		strcpy(lbl, folderFile.fileNames[i]);

		ImGui::PushID(i);

		switch (folderFile.fileTypes[i]) {
			case NONE: {
				strcat(lbl, " (Invalid, Unrecognised or Bad File)");
			}
			break;
			case BUNDLEV26: {
				strcat(lbl, " (V0026 File)");
			}
			break;
			case BUNDLEV31: {
				strcat(lbl, " (V0031 File)");
			}
			break;
			case BUNDLEV36: {
				strcat(lbl, " (V0036 File)");
			}
			break;
			case BUNDLEV40: {
				strcat(lbl, " (V0040 File)");
			}
			break;
			case GHOUL_BUNDLE: {
				strcat(lbl, " (Ghoulies Bundle)");
			}
			break;
			case GHOUL_DEMAND: {
				strcat(lbl, " (Ghoulies On-Demand)");
			}
			break;
			case PINATA_DBBUNDLE: {
				strcat(lbl, " (VP DVD)");
			}
			break;
			case PINATA_PKG: {
				strcat(lbl, " (VP PKG)");
			}
			break;
			case RR_RPK: {
				strcat(lbl, " (Rare Replay RPK)");
			}
			break;
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);
		
		ImGui::BeginDisabled(folderFile.fileTypes[i] == NONE || folderFile.fileTypes[i] == PINATA_DBBUNDLE);
		if (ImGui::Selectable(lbl, imGuiWindowInfo.streamBundleSelectedItem == i, ImGuiSelectableFlags_AllowDoubleClick)) {
			if (ImGui::IsMouseDoubleClicked(0)) {
				strcat(currentFileName, "\\");
				strcat(currentFileName, folderFile.fileNames[i]);
				imGuiWindowInfo.streamBundleSelectedBundle = i + 1;
				switch (folderFile.fileTypes[i]) {
				case BUNDLEV26: {
					if (bundleFile.V26Bundle == nullptr) {
						bundleFile.V26Bundle = new BundleV26();
					}
				}
				break;
				case BUNDLEV31: {
					if (bundleFile.V31Bundle == nullptr) {
						bundleFile.V31Bundle = new BundleV31();
					}
				}
				break;
				case BUNDLEV36: {
					if (bundleFile.V36Bundle == nullptr) {
						bundleFile.V36Bundle = new BundleV36();
					}
					bundleFile.V36Bundle->readStandaloneBundleFile(currentFileName);
				}
				break;
				case BUNDLEV40: {
					if (bundleFile.V40Bundle == nullptr) {
						bundleFile.V40Bundle = new BundleV40();
					}
					bundleFile.V40Bundle->readStandaloneBundleFile(currentFileName);
				}
				break;
				case GHOUL_BUNDLE: {
					ghoulBundleFile.readStandaloneBundleFile(currentFileName);
				}
				break;
				case GHOUL_DEMAND: {
					ghoulDemandFile.readStandaloneDemandFile(currentFileName);
				}
				break;
				case PINATA_PKG: {
					PinataPKGFile.readStandalonePkgFile(currentFileName);
				}
				break;
				case RR_RPK: {
					rpkFile.readStandaloneRPKFile(currentFileName);
				}
				break;
				}
				folderFile.currentType = folderFile.fileTypes[i];
			}
			if (imGuiWindowInfo.streamBundleSelectedItem == i) {
				imGuiWindowInfo.streamBundleSelectedItem = -1;
			}
			else {
				imGuiWindowInfo.streamBundleSelectedItem = i;
			}
		}
		ImGui::EndDisabled();

		ImGui::PopID();
	}
}
#pragma endregion

void readMarkerFile(char* data) {
	GetMarkerEditorWindowParameters()->isFileActive = false;

	GetMarkerEditorWindowParameters()->activeMarker.ReadMarkerFile(data);

	GetMarkerEditorWindowParameters()->isFileActive = true;

	SetupMarkerEditorWindow(false);

	CloseLoadingPromptWidget();
}

void readLoctextFile(char* data, int32_t startEndian) {
	LoctextWindowParams* locParams = getLoctextWindowParams();
	locParams->ready = false;

	if (locParams->activeLoctext != nullptr) {
		delete locParams->activeLoctext;
		locParams->activeLoctext = nullptr;
	}

	locParams->activeLoctext = new LoctextFile();
	locParams->activeLoctext->ParseLoctextData(data);
	if (startEndian == 0 || startEndian == 1) {
		//locParams->activeLoctext->startEndianness = startEndian;
	}
	

	locParams->ready = true;

	locParams->showLoctextEditor = true;

	CloseLoadingPromptWidget();
}

void handleSavingAsync(const char* fileName) {
	switch (fileType) {
	case BUNDLEV36: { SetupLoadingBarPromptWidget("Currently saving bundle file...", bundleFile.V36Bundle->header.numSections); writeCaffFile(fileName); } break;
	case STREAMEDBUNDLE: { SetupLoadingBarPromptWidget("Currently saving streamed bundle file...", streamBundleFile.header.numEntries); writeStreamBundleFile(fileName); } break;
	case GHOUL_BUNDLE: { SetupLoadingBarPromptWidget("Currently saving bundle file...", ghoulBundleFile.entryCount); ghoulBundleFile.writeToFile(fileName); } break;
	case PINATA_PKG: { SetupLoadingBarPromptWidget("Currently saving PKG file...", PinataPKGFile.header.entryCount); PinataPKGFile.writePinataPKG(fileName); } break;
	}

	CloseLoadingBarPromptWidget();
}

void writeCaffFile(const char* fileName) {

	if (!bundleSetup.isDirty) {
		PrintMessage("No changes have been made to the CAFF file.\n");
	}

	if (bundleFile.V36Bundle->header.compression) {
		CloseLoadingBarPromptWidget();
		FireMessage("Writing Compressed CAFF File", "We currently don't support saving files to a compressed form. Apologies.", ErrorType_Info);
		//printf("We currently don't support saving compressed files.\n");
		return;
	}

	FILE* newFile = fopen(fileName, "wb");

	if (newFile == nullptr) {
		CloseLoadingBarPromptWidget();
		switch (errno) {
		default:
			//ASSERT("An unmanaged error has occured while attempting to open the CAFF file for writing. Error - %d\n", errno);
			FireMessage("Error Writing CAFF File", "An unmanaged error has occured while attempting to open the CAFF file for writing.", ErrorType_Error);
			return;
		case ENOENT:
			//ASSERT("No such file or directory could be found... while attempting to open the active CAFF file for writing. This should never be able to be reached.\n");
			FireMessage("Error Writing CAFF File", "No such file or directory could be found.\n...while attempting to open the active CAFF file for writing.\nThis should never be able to be reached.", ErrorType_Error);
			return;
		case EACCES:
			//ASSERT("A permission denied error occured while attempting to open the CAFF file for writing. File might be set to read-only.\n");
			FireMessage("Error Writing CAFF File", "A permission denied error occured while attempting to open the CAFF file for writing.\nThe file is most likely set to be read-only.", ErrorType_Error);
			return;
		case EIO:
			//ASSERT("An I/O error occured while attempting to open the CAFF file for writing.\n");
			FireMessage("Error Writing CAFF File", "An I/O error occured while attempting to open the CAFF file for writing.", ErrorType_Error);
			return;
		}
	}

	try {
		bundleFile.V36Bundle->writeBundleFileHeader(newFile);
		bundleFile.V36Bundle->writeBundleFileSection(newFile);
		
		if (!bundleFile.V36Bundle->header.compression && bundleFile.V36Bundle->internallyCompressed) {
			//char* sectTData = InflateData(bundleFile.V36Bundle->bundleData + bundleFile.V36Bundle->header.headerSize, 6, bundleFile.V36Bundle->header.sectTable.compressedSize, bundleFile.V36Bundle->header.sectTable.size);
			char* fileTData = InflateData(bundleFile.V36Bundle->bundleData + bundleFile.V36Bundle->header.headerSize + bundleFile.V36Bundle->header.sectTable.compressedSize, 6, bundleFile.V36Bundle->header.relocTable.compressedSize, bundleFile.V36Bundle->header.relocTable.size);

			//fwrite(sectTData, 1, bundleFile.V36Bundle->header.sectTable.size, newFile);
			fwrite(fileTData, 1, bundleFile.V36Bundle->header.relocTable.size, newFile);
			
			//free(sectTData);
			free(fileTData);
		}
		else {
			//fwrite(bundleFile.V36Bundle->bundleData + bundleFile.V36Bundle->header.headerSize, 1, bundleFile.V36Bundle->header.sectTable.size, newFile);
			fwrite(bundleFile.V36Bundle->bundleData + bundleFile.V36Bundle->header.headerSize + bundleFile.V36Bundle->header.sectTable.size, 1, bundleFile.V36Bundle->header.relocTable.size, newFile);
		}

		int32_t baseOffset = bundleFile.V36Bundle->header.headerSize + bundleFile.V36Bundle->header.sectTable.compressedSize + bundleFile.V36Bundle->header.relocTable.compressedSize;

		// Allocate a padding buffer to use for writing necessary padding.
		char* buffer = (char*)malloc(0x1000);
		memset(buffer, 0, 0x1000);

		for (int32_t i = 0; i < bundleFile.V36Bundle->header.numSectionTypes; i++) {

			int32_t shiftingOffset = 0;
			int32_t sectSize = 0;

			for (int32_t f = 0; f < bundleFile.V36Bundle->header.numAssets; f++) {
				int32_t id = bundleFile.V36Bundle->GetMatchingFileInfoIdx(f + 1, i + 1);
				if (id == -1) {
					continue;
				}

				int32_t offsetRemains = 0;
				int32_t originalPos = 0;
				int32_t newSize = 0;
				int32_t boundarySize = 0x10;

				char* lbl = bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[f];
				if (strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[f], "aid_") != NULL) {
					lbl = strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[f], "aid_");
				}

				PRINT("File Info [File %d - Section %d] - %s>\n", f + 1, i + 1, lbl);

				// .texturegpu has a buffer allocation of 4096. Every other section appears to have a buffer allocation of 16.
				bool isGPUSect = bundleFile.V36Bundle->isGPUSection(bundleFile.V36Bundle->sectionTable.fileInfos[id].sectionType - 1);
				bool isStreamSect = bundleFile.V36Bundle->isStreamSection(bundleFile.V36Bundle->sectionTable.fileInfos[id].sectionType - 1);
				bool isTexture = isGPUSect && IsValidTextureFile(lbl + 4);
				bool isModel = isGPUSect && IsValidModelFile(lbl + 4);
				bool isModelStream = isStreamSect && IsValidModelFile(lbl + 4);

				if (isTexture) { // Textures have the largest boundary space, needing to be on a boundary of 4096 bytes.
					boundarySize = 0x1000;
				}
				else if (isModel) { // Models are on a boundary of 32 bytes.
					boundarySize = 0x20;
				}
				else if (isModelStream) { // Model entries on the stream sect are on a boundary of 8 bytes.
					boundarySize = 4;
				}
				else { // Most files (such as the ones in the data section) are on a boundary of 16 bytes.
					boundarySize = 0x10;
				}

				if (bundleSetup.doesBufferedSaveExist(f + 1, i + 1)) {
					int32_t bufferedSaveId = bundleSetup.getIdOfBufferedSave(f + 1, i + 1);

					if (f + 1 < bundleFile.V36Bundle->header.numAssets && (bundleSetup.bufferedSaves[bufferedSaveId].dataSize % boundarySize) != 0) {
						offsetRemains = bundleSetup.bufferedSaves[bufferedSaveId].dataSize % boundarySize;
					}
					else {
						offsetRemains = boundarySize;
					}

					newSize = bundleSetup.bufferedSaves[bufferedSaveId].dataSize + (boundarySize - offsetRemains);

					fwrite(bundleSetup.bufferedSaves[bufferedSaveId].savedData, bundleSetup.bufferedSaves[bufferedSaveId].dataSize, 1, newFile);
					fwrite(buffer, 1, (boundarySize - offsetRemains), newFile);

					// Grab the current pos
					int32_t tempPos = ftell(newFile);
					fseek(newFile, bundleFile.V36Bundle->sectionTable.fileInfosOffset + (id * 0xE) + 4, SEEK_SET);

					// Write new file info data to accomodate for the new offset.
					int32_t beShiftingOffset = flipEndian(shiftingOffset);
					int32_t beDataSize = flipEndian(bundleSetup.bufferedSaves[bufferedSaveId].dataSize);
					fwrite(&beShiftingOffset, 4, 1, newFile);
					fwrite(&beDataSize, 4, 1, newFile);

					// return to our original pos.
					fseek(newFile, tempPos, SEEK_SET);

					shiftingOffset += bundleSetup.bufferedSaves[bufferedSaveId].dataSize + (boundarySize - offsetRemains);

					PRINT("File Info [File %d - Section %d] - <New Data Size - %d, Default Offset - %d, Next Offset - %d (%d)>\n", f + 1, i + 1, bundleSetup.bufferedSaves[bufferedSaveId].dataSize, bundleFile.V36Bundle->sectionTable.fileInfos[id].start, shiftingOffset, boundarySize - offsetRemains);
				}
				else {
					if (f + 1 < bundleFile.V36Bundle->header.numAssets && (bundleFile.V36Bundle->sectionTable.fileInfos[id].size % boundarySize) != 0) {
						offsetRemains = bundleFile.V36Bundle->sectionTable.fileInfos[id].size % boundarySize;
					}
					else {
						offsetRemains = boundarySize;
					}

					newSize = bundleFile.V36Bundle->sectionTable.fileInfos[id].size + (boundarySize - offsetRemains);

					char* fileData = bundleFile.V36Bundle->getFileData(id);
					fwrite(fileData, 1, bundleFile.V36Bundle->sectionTable.fileInfos[id].size, newFile);

					free(fileData);

					fwrite(buffer, 1, (boundarySize - offsetRemains), newFile);

					// Grab the current pos
					int32_t tempPos = ftell(newFile);
					fseek(newFile, bundleFile.V36Bundle->sectionTable.fileInfosOffset + (id * 0xE) + 4, SEEK_SET);

					// Write new file info data to accomodate for the new offset.
					int32_t beShiftingOffset = flipEndian(shiftingOffset);
					int32_t beDataSize = flipEndian(bundleFile.V36Bundle->sectionTable.fileInfos[id].size);
					fwrite(&beShiftingOffset, 4, 1, newFile);
					fwrite(&beDataSize, 4, 1, newFile);

					// return to our original pos.
					fseek(newFile, tempPos, SEEK_SET);

					shiftingOffset += bundleFile.V36Bundle->sectionTable.fileInfos[id].size + (boundarySize - offsetRemains);
					PRINT("File Info [File %d - Section %d] - <Data Size - %d, Default Offset - %d, Next Offset - %d (%d)>\n", f + 1, i + 1, bundleFile.V36Bundle->sectionTable.fileInfos[id].size, bundleFile.V36Bundle->sectionTable.fileInfos[id].start, shiftingOffset, boundarySize - offsetRemains);
				}

				IncreaseCurrentSavedOnLoadingWidget();
				sectSize += newSize;
			}

			baseOffset += bundleFile.V36Bundle->sectionTable.entries[i].size;

			// Grab the current pos
			int32_t tempPos = ftell(newFile);
			fseek(newFile, bundleFile.V36Bundle->header.headerSize + (i * 0x21) + 0x9, SEEK_SET);

			// Write new file info data to accomodate for the new offset.
			int32_t beSectSize = flipEndian(sectSize);
			fwrite(&beSectSize, 4, 1, newFile);

			fseek(newFile, bundleFile.V36Bundle->header.headerSize + (i * 0x21) + 0x1D, SEEK_SET);
			fwrite(&beSectSize, 4, 1, newFile);

			// return to our original pos.
			fseek(newFile, tempPos, SEEK_SET);
		}
	}
	catch (int32_t e) {
		CloseLoadingBarPromptWidget();
		switch (e) {
		default:
			//PRINT("An unmanaged error has occured while attempting to write to the CAFF file. Error - %d\n", e);
			FireMessage("Error Writing CAFF File", "An unmanaged error has occured while attempting to write to the CAFF file.", ErrorType_Error);
			break;
		case ENOENT:
			//PRINT("No such file or directory could be found... while attempting to write to the active CAFF file. This should never be able to be reached.\n");
			FireMessage("Error Writing CAFF File", "No such file or directory could be found.\n...while attempting to write to the active CAFF file.\nThis should never be able to be reached.", ErrorType_Error);
			break;
		case EACCES:
			//PRINT("A permission denied error occured while attempting to write to the CAFF file. File might be set to read-only.\n");
			FireMessage("Error Writing CAFF File", "A permission denied error occured while attempting to write to the CAFF file. File might be set to read-only.", ErrorType_Error);
			break;
		case EIO:
			//PRINT("An I/O error occured while attempting to write to the CAFF file.\n");
			FireMessage("Error Writing CAFF File", "An I/O error occured while attempting to write to the CAFF file.", ErrorType_Error);
			break;
		case EINVAL:
			//PRINT("An invalid argument was passed to a function while attempting to write to the CAFF file.\n");
			FireMessage("Error Writing CAFF File", "An invalid argument was passed to a function while attempting to write to the CAFF file.", ErrorType_Error);
			break;
		}
	}

	fflush(newFile);
	fclose(newFile);

	CloseLoadingBarPromptWidget();
}

void readOtherSupportedFile(int32_t type) {
	if (currentFileName == nullptr || currentFileName[0] == '\0') {
		FireMessageF("Bad Filename", "A bad filename was passed into %s.\n", ErrorType_Error, __func__);
		return;
	}

	SetupLoadingPromptWidget("Currently reading the file. Please wait.");

	if (type == SupportedFileType::GHOUL_BUNDLE) {
		if (!ghoulBundleFile.readStandaloneBundleFile(currentFileName)) {
			CloseLoadingPromptWidget();
			FireMessage("Bad File", "Either the file provided is bad or this is not a valid bundle file.\n", ErrorType_Warn);
			imGuiWindowInfo.saveData.targetType = NONE;
			isTimerCounting = false;
			return;
		}
		fileType = SupportedFileType::GHOUL_BUNDLE;

		/*char* bicFile = (char*)malloc(strlen(currentFileName + 1));
		strcpy(bicFile, currentFileName);

		char* bnlPtr = strstr(bicFile, ".bnl");
		if (bnlPtr == nullptr) {
			free(bicFile);
			return;
		}
		bnlPtr[2] = 'i';
		bnlPtr[3] = 'c';

		Ghoulies::AssetInventory invFile;
		invFile.ReadStandaloneFile(bicFile);

		if (invFile.entryCount == 0) {
			free(bicFile);
			return;
		}
		bnlPtr[1] = 'c';
		bnlPtr[2] = 's';
		bnlPtr[3] = 'v';
		invFile.ExportToFile(bicFile);

		free(bicFile);*/
	}

	if (type == SupportedFileType::STREAMEDBUNDLE) {
		if (!streamBundleFile.readStandaloneStreamBundleFile(currentFileName)) {
			CloseLoadingPromptWidget();
			FireMessage("Bad File", "Either the file provided is bad or this is not a valid streambundle file.\n", ErrorType_Warn);
			imGuiWindowInfo.saveData.targetType = NONE;
			isTimerCounting = false;
			return;
		}
		fileType = STREAMEDBUNDLE;
	}

	if (type == SupportedFileType::GHOUL_DEMAND) {
		if (!ghoulDemandFile.readStandaloneDemandFile(currentFileName)) {
			CloseLoadingPromptWidget();
			FireMessage("Bad File", "Either the file provided is bad or this is not a valid demand file.\n", ErrorType_Warn);
			imGuiWindowInfo.saveData.targetType = NONE;
			isTimerCounting = false;
			return;
		}
		fileType = SupportedFileType::GHOUL_DEMAND;
	}

	if (type == SupportedFileType::PINATA_DBBUNDLE) {
		if (!PinataDbBundleFile.readStandaloneDbBundleFiles(currentFileName)) {
			CloseLoadingPromptWidget();
			FireMessage("Bad File", "A problem was encountered while reading the data.\nThe files might be bad or the files required aren't in the directory given.", ErrorType_Warn);
			imGuiWindowInfo.saveData.targetType = NONE;
			isTimerCounting = false;
			return;
		}
		fileType = SupportedFileType::PINATA_DBBUNDLE;
	}

	if (type == SupportedFileType::PINATA_PKG) {
		if (!PinataPKGFile.readStandalonePkgFile(currentFileName)) {
			CloseLoadingPromptWidget();
			FireMessage("Bad File", "Either the file provided is bad or this is not a valid PKG file.\n", ErrorType_Warn);
			imGuiWindowInfo.saveData.targetType = NONE;
			isTimerCounting = false;
			return;
		}
		fileType = SupportedFileType::PINATA_PKG;
	}

	if (type == SupportedFileType::RR_RPK) {
		if (!rpkFile.readStandaloneRPKFile(currentFileName)) {
			CloseLoadingPromptWidget();
			FireMessage("Bad File", "Either the file provided is bad or this is not a valid RPK file.\n", ErrorType_Warn);
			imGuiWindowInfo.saveData.targetType = NONE;
			return;
		}
		fileType = SupportedFileType::RR_RPK;
	}

	imGuiWindowInfo.saveData.targetType = NONE;
	isTimerCounting = false;
	CloseLoadingPromptWidget();
}

void readCaffFile() {
	if (currentFileName == nullptr || currentFileName[0] == '\0') {
		FireMessageF("Bad File", "A bad filename was passed into %s.\n", ErrorType_Error, __func__);
		return;
	}
	FILE* fdart = fopen(currentFileName, "rb");

	char* outData = nullptr;

	unsigned short val = 0;
	fread(&val, 2, 1, fdart);

	fseek(fdart, 0, SEEK_SET);

	PRINT("%04X\n", val);

	if (val == 0xF50F) { // Failsafe until we can reverse engineer the Xbox 360 specific compression.
		fclose(fdart);
		char* path = getenv("PATH");
		
		int ret = 1;
		// If we have the Xbox 360 SDK installed already, then we can fire off a command to decompress it through that for now (I do not supply it here.)
		if (strstr(path, "Microsoft Xbox 360 SDK"))
		{
			char commandBuf[1024] = {0};
			sprintf(commandBuf, "xbdecompress \"%s\" \"%s_decompressed\"", currentFileName, currentFileName);
			ret = std::system(commandBuf);
		}
		printf("%d\n", ret);
		
		// If we fail (or we just don't have the SDK installed) then end it here.
		if (ret != 0)
		{
			CloseLoadingPromptWidget();
			FireMessage("XBCompressed File", "The file provided was compressed with xbcompress.\nPlease run the file through xbdecompress first.\n", ErrorType_Info);
			return;
		}
		
		// If everything goes right, then switch to our new file and continue.
		if (ret == 0)
		{
			strcat(currentFileName, "_decompressed");
			fdart = fopen(currentFileName, "rb");
		}
	}

	// We only need to get about the first 0x14 bytes of data.
	if (val == 0xDA78) {
		SetupLoadingPromptWidget("Currently decompressing the file. Please wait.");
		outData = inf(fdart);
		PRINT("comp\n");
	}

	fclose(fdart);

	if (val != 0xDA78) {
		outData = ReadContentsFromFile(currentFileName);
		PRINT("no comp\n");
	}

	PRINT("%08X\n", outData);

	uint32_t caffMagic;

	memcpy(&caffMagic, outData, 4);

	char caffVersion[0x10];

	memcpy(&caffVersion, outData + 4, 0x10);

	PRINT("MAGIC: %08x, VERSION: %s\n", caffMagic, caffVersion);

	if (caffMagic != 0x46464143) { 
		CloseLoadingPromptWidget();
		FireMessage("Bad File", "The file supplied is not a valid bundle file.\n", ErrorType_Warn);
		return; 
	}

	SetupLoadingPromptWidget("Currently reading the file. Please wait.");

	// Check if the read magic matches the one for a bundle or streambundle.
	if (caffMagic == 0x46464143) {
		PRINT("About to start reading a standalone bundle file.\n");

		SupportedFileType type = NONE;

		if (strncmp(caffVersion, BUNDLEV26_VER, 16) == 0) {
			type = BUNDLEV26;
		}

		if (strncmp(caffVersion, BUNDLEV31_VER, 16) == 0) {
			type = BUNDLEV31;
		}

		if (strncmp(caffVersion, BUNDLEV36_VER, 16) == 0) {
			type = BUNDLEV36;
		}

		if (strncmp(caffVersion, BUNDLEV40_VER, 16) == 0) {
			type = BUNDLEV40;
		}

		activeKameoDBFile.isLoaded = false;
		
		if (!bundleFile.ReadBundleFile(outData)) {
			CloseLoadingPromptWidget();
			imGuiWindowInfo.saveData.targetType = NONE;
			isTimerCounting = false;
			return;
		}

		fileType = type;
		
		CloseLoadingPromptWidget();

		if (type == BUNDLEV31) {
			char* firstFile = bundleFile.V31Bundle->getFileData(0);

			if (firstFile != nullptr && strncmp(firstFile, "kameoDatabase", 0x20) == 0) {
				activeKameoDBFile.ReadDatabaseFile(firstFile, bundleFile.V31Bundle->header.byteswapFlags);
			}

			if (firstFile != nullptr && strcmp(firstFile, "package") == 0) {
				activeConkerPackage.ParsePackageData(firstFile, bundleFile.V31Bundle->header.byteswapFlags);
			}
		}

		if (type == BUNDLEV36) {
			PRINT("Bundle Version: %s\n", bundleFile.V36Bundle->header.versionString);
			PRINT("Bundle Header Size: %d - [%08x]\n", bundleFile.V36Bundle->headerSize(), bundleFile.V36Bundle->headerSize());
			PRINT("Bundle CRC: %u - [%08x]\n", bundleFile.V36Bundle->bundleCRC(), bundleFile.V36Bundle->bundleCRC());
			PRINT("Bundle Num. of Symbol Entries: %d - [%08x]\n", bundleFile.V36Bundle->numOfSymbols(), bundleFile.V36Bundle->numOfSymbols());
			PRINT("Bundle Num. of File Part Entries: %d - [%08x]\n", bundleFile.V36Bundle->numOfFileParts(), bundleFile.V36Bundle->numOfFileParts());

			// Specifically on the bundles for Nuts & Bolts, a manifest file will be present.
			if (bundleFile.V36Bundle->doesFileExist("manifest") != 0) {
				int32_t manifestIdx = bundleFile.V36Bundle->getFileIdxFromSymbol("manifest");
				int32_t manifestFileIdx = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(manifestIdx, 0);

				// Failsafe to ensure the IDX file was obtained correctly before we initialize and read the manifest file.
				if (manifestFileIdx != -1) {
					activeManifest = new Manifest();

					if (activeManifest == nullptr) {
						throw("An error occured while attempting to create the manifest file.");
					}
					else {
						PRINT("IDX %d\n", manifestFileIdx);

						char* manifestSect = 0;
						manifestSect = bundleFile.V36Bundle->getFileData(manifestFileIdx);
						activeManifest->ReadManifest(manifestSect);
					}
				}
				else {
					FireMessage("Failed To Load Manifest", "The manifest file exists in this file but we failed to get it.\nAid values for most entries won't appear unless this has been loaded correctly.\nReloading the file may solve this issue.\n", ErrorType_Warn);
				}
			}
		}

		if (type == BUNDLEV40) {
			PRINT("Bundle Version: %s\n", bundleFile.V40Bundle->header.versionString);
			time_t time = bundleFile.V40Bundle->header.timestamp;
			PRINT("Bundle Timestamp: %d (%s)\n", bundleFile.V40Bundle->header.timestamp, ctime(&time));
			PRINT("Bundle Header Size: %d - [%08x]\n", bundleFile.V40Bundle->headerSize(), bundleFile.V40Bundle->headerSize());
			PRINT("Bundle CRC: %u - [%08x]\n", bundleFile.V40Bundle->bundleCRC(), bundleFile.V40Bundle->bundleCRC());
			PRINT("Bundle Num. of Symbol Entries: %d - [%08x]\n", bundleFile.V40Bundle->numOfSymbols(), bundleFile.V40Bundle->numOfSymbols());
			PRINT("Bundle Num. of File Part Entries: %d - [%08x]\n", bundleFile.V40Bundle->numOfFileParts(), bundleFile.V40Bundle->numOfFileParts());

			// Specifically on the bundles for Nuts & Bolts, a manifest file will be present.
			if (bundleFile.V40Bundle->doesFileExist("manifest") != 0) {
				int32_t manifestIdx = bundleFile.V40Bundle->getFileIdxFromSymbol("manifest");
				int32_t manifestFileIdx = bundleFile.V40Bundle->getFileInfoIdxFromFileIdx(manifestIdx, 0);

				// Failsafe to ensure the IDX file was obtained correctly before we initialize and read the manifest file.
				if (manifestFileIdx != -1) {
					activeManifest = new Manifest();

					if (activeManifest == nullptr) {
						throw("An error occured while attempting to create the manifest file.");
					}
					else {
						PRINT("IDX %d\n", manifestFileIdx);

						char* manifestSect = 0;
						manifestSect = bundleFile.V40Bundle->getFileData(manifestFileIdx);
						activeManifest->ReadManifest(manifestSect);
					}
				}
				else {
					FireMessage("Failed To Load Manifest", "The manifest file exists in this file but we failed to get it.\nAid values for most entries won't appear unless this has been loaded correctly.\nReloading the file may solve this issue.\n", ErrorType_Warn);
				}
			}
		}
	}
	
	isTimerCounting = false;
	CloseLoadingPromptWidget();
	return;
}

void writeStreamBundleFile(const char* fileName) {
	if (currentFileName == nullptr || currentFileName[0] == '\0') {
		FireMessageF("Bad Filename", "A bad filename was passed into %s.\n", ErrorType_Error, __func__);
		return;
	}

	if (!bundleSetup.isDirty) {
		FireMessage("No File Changes", "No changes have been made to the CAFF file.\n", ErrorType_Info);
	}

	FILE* currentFile = fopen(currentFileName, "rb");

	if (ferror(currentFile) != 0) {
		printf("Error occured while trying to open the file.\n");
		return;
	}

	fseek(currentFile, 0L, SEEK_END);
	int32_t length = ftell(currentFile);
	fseek(currentFile, 0L, SEEK_SET);

	char* data = (char*)malloc(length);

	fread(data, sizeof(char), length, currentFile);

	fclose(currentFile);

	FILE* newFile = fopen(fileName, "wb");

	if (newFile == nullptr) {
		switch (errno) {
		default:
			FireMessageF("Error Writing File", "An unmanaged error has occured while attempting to open the CAFF file for writing. Error - %d\n", ErrorType_Error, errno);
			return;
		case ENOENT:
			FireMessage("Error Writing File", "No such file or directory could be found... while attempting to open the active CAFF file for writing. This should never be able to be reached.\n", ErrorType_Error);
			return;
		case EACCES:
			FireMessage("Error Writing File", "A permission denied error occured while attempting to open the CAFF file for writing. File might be set to read-only.\n", ErrorType_Error);
			return;
		case EIO:
			FireMessage("Error Writing File", "An I/O error occured while attempting to open the CAFF file for writing.\n", ErrorType_Error);
			return;
		}
	}

	try {
		fwrite(data, 1, 0x10, newFile);

		int32_t entryTotalSize = streamBundleFile.header.numEntries * 0xC;
		int32_t refTotalSize = streamBundleFile.header.numParents * 0x4;

		int32_t refCount = flipEndian(streamBundleFile.header.numParents);
		fwrite(&refCount, 4, 1, newFile);

		for (int32_t i = 0; i < streamBundleFile.header.numParents; i++) {
			uint32_t ref = flipEndian(streamBundleFile.header.referenceTable[i]);
			fwrite(&ref, 4, 1, newFile);
		}

		int32_t offset = 0x14 + refTotalSize + entryTotalSize;

		for (int32_t i = 0; i < streamBundleFile.header.numEntries; i++) {
			int32_t writeAid = flipEndian(streamBundleFile.fileEntries[i].assetId);
			int32_t writeOffset = flipEndian(offset);
			int32_t writeSize = flipEndian(streamBundleFile.fileEntries[i].assetSize);

			int32_t sizeOfData = streamBundleFile.fileEntries[i].assetSize;

			if (bundleSetup.doesBufferedSaveExist(i, 0)) {
				writeSize = flipEndian(bundleSetup.bufferedSaves[bundleSetup.getIdOfBufferedSave(i, 0)].dataSize);
				sizeOfData = bundleSetup.bufferedSaves[bundleSetup.getIdOfBufferedSave(i, 0)].dataSize;
			}

			fwrite(&writeAid, 4, 1, newFile);
			fwrite(&writeOffset, 4, 1, newFile);
			fwrite(&writeSize, 4, 1, newFile);

			offset += sizeOfData;
		}

		for (int32_t i = 0; i < streamBundleFile.header.numEntries; i++) {
			if (bundleSetup.doesBufferedSaveExist(i, 0)) {
				fwrite(bundleSetup.bufferedSaves[bundleSetup.getIdOfBufferedSave(i, 0)].savedData, 1, bundleSetup.bufferedSaves[bundleSetup.getIdOfBufferedSave(i, 0)].dataSize, newFile);
			}
			else {
				fwrite(data + streamBundleFile.fileEntries[i].startOffset, 1, streamBundleFile.fileEntries[i].assetSize, newFile);
			}

			imGuiWindowInfo.saveData.currentSaved++;
		}
	}
	catch (int32_t e) {
		switch (e) {
		default:
			FireMessageF("Error Writing File", "An unmanaged error has occured while attempting to write to the CAFF file. Error - %d\n", ErrorType_Error, e);
			break;
		case ENOENT:
			FireMessage("Error Writing File", "No such file or directory could be found... while attempting to write to the active CAFF file. This should never be able to be reached.\n", ErrorType_Error);
			break;
		case EACCES:
			FireMessage("Error Writing File", "A permission denied error occured while attempting to write to the CAFF file. File might be set to read-only.\n", ErrorType_Error);
			break;
		case EIO:
			FireMessage("Error Writing File", "An I/O error occured while attempting to write to the CAFF file.\n", ErrorType_Error);
			break;
		case EINVAL:
			FireMessage("Error Writing File", "An invalid argument was passed to a function while attempting to write to the CAFF file.\n", ErrorType_Error);
			break;
		}
	}

	fflush(newFile);
	fclose(newFile);
}

void writeDataToFile(const char* fileName, const char* filter, char *data, size_t dataSize) {
	char* outPath;

	if (NFD_PickFolderU8(&outPath, fileName) == NFD_OKAY) {

		char* buf = (char*)malloc(1024);
		sprintf(buf, "%s\\%s%s", outPath, fileName, filter);

		printf("%s\n",outPath);

		FILE* writeFile = fopen(buf, "wb");

		if (writeFile == NULL) {
			printf("An error occured while creating the output file (%s).\n", buf);
			return;
		}

		size_t written = fwrite(data, sizeof(char), dataSize, writeFile);

		if (written != dataSize) {
			printf("An error occured while writing data to output file. (Error code 0x%08X)\n", errno);
		}

		int32_t flush = fflush(writeFile);

		if (flush != 0) {
			printf("An error occured while flushing data to output file. (Error code 0x%08X)\n", errno);
		}

		fclose(writeFile);

		free((void*)buf);
	}
}

/// <summary>
/// Disposes of any active file.
/// </summary>
void disposeAndCloseActiveFile() {
	if (fileType != STREAMEDBUNDLE && fileType != PINATA_PKG) {
		bundleFile.ClearActiveBundleFile();
	}

	streamBundleFile.ClearActiveData();

	ghoulBundleFile.ClearBundleFileData();
	ghoulDemandFile.ClearActiveData();
	PinataDbBundleFile.ClearActiveBundleData();
	PinataPKGFile.ClearActiveData();
	rpkFile.ClearActiveData();
	folderFile.ClearActiveData();

	imGuiWindowInfo.streamBundleSelectedItem = -1;
	imGuiWindowInfo.streamBundleSelectedBundle = -1;
	fileId = -1;
	fileIdx = -1;
	assetType = -1;

	if (activeManifest != nullptr) {
		delete(activeManifest);
		activeManifest = nullptr;
	}
	
	if (activeTex != nullptr) {
		free(activeTex);
		activeTex = nullptr;
	}

	activeXboxTex.refresh = true;

	if (activeGhoulTex != nullptr) {
		activeGhoulTex->refresh = true;
		free(activeGhoulTex);
		activeGhoulTex = nullptr;
	}

	if (tempTexInt != -1) {
		glDeleteTextures(1, &tempTexInt);
	}

	tempTexInt = -1;
	fileType = SupportedFileType::NONE;
	imGuiWindowInfo.saveData.targetType = NONE;
}

void disposeAndCloseDataForFolderFile() {
	bundleFile.ClearActiveBundleFile();
	streamBundleFile.ClearActiveData();
	ghoulBundleFile.ClearBundleFileData();
	ghoulDemandFile.ClearActiveData();
	PinataDbBundleFile.ClearActiveBundleData();
	PinataPKGFile.ClearActiveData();
	rpkFile.ClearActiveData();

	imGuiWindowInfo.streamBundleSelectedItem = -1;
	imGuiWindowInfo.streamBundleSelectedBundle = -1;
	fileId = -1;
	fileIdx = -1;
	assetType = -1;
	folderFile.currentType = NONE;

	memset(currentFileName, 0, MAX_PATH);
	strcpy(currentFileName, folderFile.currentDirectory);

	if (activeManifest != nullptr) {
		delete(activeManifest);
		activeManifest = nullptr;
	}

	if (activeTex != nullptr) {
		free(activeTex);
		activeTex = nullptr;
	}

	activeXboxTex.refresh = true;

	if (activeGhoulTex != nullptr) {
		activeGhoulTex->refresh = true;
		free(activeGhoulTex);
		activeGhoulTex = nullptr;
	}

	if (tempTexInt != -1) {
		glDeleteTextures(1, &tempTexInt);
	}

	tempTexInt = -1;
}

void TestBundleRecompilation() {
	for (int32_t i = 0; i < bundleFile.V36Bundle->header.numSectionTypes; i++) {

		int32_t shiftingOffset = 0;
		int32_t sectSize = 0;
		
		char typeStr[32] = {0};

		for (int32_t f = 0; f < bundleFile.V36Bundle->header.numAssets; f++) {
			int32_t id = bundleFile.V36Bundle->GetMatchingFileInfoIdx(f + 1, i + 1);
			if (id == -1) {
				printf("Entry %s (%d - %d) is not valid. Skipping.\n", bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[f], f + 1, i + 1);
				continue;
			}
			memset(typeStr, 0, 32);

			int32_t offsetRemains = 0;
			int32_t originalPos = 0;
			int32_t newSize = 0;
			int32_t boundarySize = 0x10;

			char* lbl = bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[f];
			if (strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[f], "aid_") != NULL) {
				lbl = strstr(bundleFile.V36Bundle->sectionTable.fileLabelTable.fileLabels[f], "aid_");
				assetGetTypeFromString(lbl, typeStr);
			}
			
			int32_t type = GetAssetIDFromType(typeStr);

			printf("File Info [File %d - Section %d] - %s>", f + 1, i + 1, lbl);

			// .texturegpu has a buffer allocation of 4096. Every other section appears to have a buffer allocation of 16.
			/*bool isGPUSect = bundleFile.V36Bundle->isGPUSection(bundleFile.V36Bundle->sectionTable.fileInfos[id].sectionType - 1);
			bool isStreamSect = bundleFile.V36Bundle->isStreamSection(bundleFile.V36Bundle->sectionTable.fileInfos[id].sectionType - 1);
			bool isTexture = isGPUSect && IsValidTextureFile(lbl + 4);
			bool isModel = isGPUSect && IsValidModelFile(lbl + 4);
			bool isModelStream = isStreamSect && IsValidModelFile(lbl + 4);

			if (isTexture) { // Textures have the largest boundary space, needing to be on a boundary of 4096 bytes.
				boundarySize = PADDINGSIZE_TEXTUREGPU;
			}
			else if (isModel) { // Models are on a boundary of 32 bytes.
				boundarySize = PADDINGSIZE_MODELGPU;
			}
			else if (isModelStream) { // Model entries on the stream sect are on a boundary of 8 bytes.
				boundarySize = PADDINGSIZE_MODELSTREAM;
			}
			else { // Most files (such as the ones in the data section) are on a boundary of 16 bytes.
				boundarySize = PADDINGSIZE_STANDARD;
			}*/
			
			if (bundleFile.V36Bundle->sectionTable.fileInfos[id].startAlignment == 5 || bundleFile.V36Bundle->sectionTable.fileInfos[id].startAlignment == 4) {
				boundarySize = PADDINGSIZE_STANDARD;
			}
			if (bundleFile.V36Bundle->sectionTable.fileInfos[id].startAlignment == 12) {
				boundarySize = PADDINGSIZE_TEXTUREGPU;
			}

			// Check what the next item in front of us is.
			int32_t nextId = bundleFile.V36Bundle->GetMatchingFileInfoIdx(f + 2, i + 1);
			if (nextId != -1) {
				if (bundleFile.V36Bundle->sectionTable.fileInfos[nextId].startAlignment == 5 && bundleFile.V36Bundle->sectionTable.fileInfos[id].startAlignment == 4) {
					boundarySize = PADDINGSIZE_MODELGPU;
				}
			}

			if (f + 1 < bundleFile.V36Bundle->header.numAssets && (bundleFile.V36Bundle->sectionTable.fileInfos[id].size % boundarySize) != 0) {
				offsetRemains = bundleFile.V36Bundle->sectionTable.fileInfos[id].size % boundarySize;
			}
			else {
				offsetRemains = boundarySize;
			}

			newSize = bundleFile.V36Bundle->sectionTable.fileInfos[id].size + (boundarySize - offsetRemains);

			shiftingOffset += bundleFile.V36Bundle->sectionTable.fileInfos[id].size + (boundarySize - offsetRemains);
			printf("\n");

			printf("File Info [File %d - Section %d] - {", f + 1, i + 1);
			printf(" Boundary Size - %d", boundarySize);
			printf(" Data Size - %d, Default Offset - %d, Next Offset - %d (%d)>", bundleFile.V36Bundle->sectionTable.fileInfos[id].size, bundleFile.V36Bundle->sectionTable.fileInfos[id].start, shiftingOffset, boundarySize - offsetRemains);

			if (nextId != -1) {
				int32_t nextOffset = bundleFile.V36Bundle->sectionTable.fileInfos[nextId].start;

				if (nextOffset != shiftingOffset) {
					printf(" | Error with padding. Expected offset is %d, our offset is off by %d.", nextOffset, nextOffset - shiftingOffset);
				}
			}
			printf(" }\n");

			sectSize += newSize;
		}
	}
}

void ReadGhoulBundleTexture() {
	char* dataSect = ghoulBundleFile.GetFileData(fileId);

	activeGhoulTex->ParseTextureHeader(dataSect);

	free(dataSect);

	char* texData = (char*)malloc(activeGhoulTex->header.chunkSize);

	char* gpuSect = ghoulBundleFile.GetFileGPUForTexture(fileId);

	memcpy(texData, gpuSect + (activeGhoulTex->header.chunkSize * activeGhoulTex->framePos), activeGhoulTex->header.chunkSize);

	if (tempTexInt != -1) {
		glDeleteTextures(1, &tempTexInt);
	}

	tempTexInt = LoadImageFromData_Base(texData, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.format);
	printf("tempTexInt %d\n", tempTexInt);

	free(texData);
	free(gpuSect);
}

void ReadConkerLiveReloadedTexture(char* gpuData) {

	if (tempTexInt != -1) {
		glDeleteTextures(1, &tempTexInt);
	}

	tempTexInt = LoadImageFromData_Base(gpuData, activeXboxTex.header.width, activeXboxTex.header.height, activeXboxTex.header.format);
	printf("tempTexInt %d\n", tempTexInt);
}

void ReadGhoulDemandTexture() {
	char* texData = (char*)malloc(activeGhoulTex->gpuHeader.chunkSize);
	memcpy(texData, ghoulDemandFile.dataPtr + ghoulDemandFile.gpuSectOffset + activeGhoulTex->gpuHeader.offset + (activeGhoulTex->header.chunkSize * activeGhoulTex->framePos), activeGhoulTex->header.chunkSize);

	if (tempTexInt != -1) {
		glDeleteTextures(1, &tempTexInt);
	}

	tempTexInt = LoadImageFromData_Base(texData, activeGhoulTex->header.width, activeGhoulTex->header.height, activeGhoulTex->header.format);
	printf("tempTexInt %d\n", tempTexInt);
	free(texData);
}

void ReadPinataTexture() {
	int32_t gpuInfoIdx = bundleFile.V36Bundle->getFileInfoIdxFromFileIdx(fileId, 1);

	if (gpuInfoIdx == -1) return;

	char* texData = (char*)malloc(activeTex->pinataTexture.sizeOfOneFrame);

	char* gpuSect = bundleFile.V36Bundle->getFileData(gpuInfoIdx);

	memcpy(texData, gpuSect, activeTex->pinataTexture.sizeOfOneFrame);

	if (tempTexInt != -1) {
		glDeleteTextures(1, &tempTexInt);
	}

	tempTexInt = LoadImageFromData_Pinata(texData, activeTex->pinataTexture.width, activeTex->pinataTexture.height, Pinata::ConvertVPFormatToD3D9Format(activeTex->pinataTexture.format));
	printf("tempTexInt %d\n", tempTexInt);

	free(texData);
	free(gpuSect);
}

void ExportXenonTextures(char* exportPath, char* baseLabel)
{
	char filePath[2048];
	
	int32_t sectGpu = bundleFile.V36Bundle->getGPUFileInfoIdxFromFileIdx(fileId);
	char* gpuSect = bundleFile.V36Bundle->getFileData(sectGpu);

	int32_t bpp = 4;
	int32_t width = activeTex->headerSect.width;
	int32_t height = activeTex->headerSect.height;
	
	uint32_t format = activeTex->headerSect.format;

	if (activeTex->headerSect.mipOffset != -1) {
		width = width / 2;
		height = height / 2;
	}
	
	switch (format)
	{
	case d3d9::D3DFMT_DXT1:
	case d3d9::D3DFMT_LIN_DXT1:
		{
			bpp = 2;
			int32_t remainW = width % 128;
			int32_t remainH = height % 128;
			if (remainW != 0)
			{
				width = width + (128 - remainW);
			}
			if (remainH != 0)
			{
				height = height + (128 - remainH);
			}
		}
	break;
	case d3d9::D3DFMT_DXT3:
	case d3d9::D3DFMT_LIN_DXT3:
	case d3d9::D3DFMT_DXT3A:
	case d3d9::D3DFMT_LIN_DXT3A:
	case d3d9::D3DFMT_DXT5:
	case d3d9::D3DFMT_LIN_DXT5:
	case d3d9::D3DFMT_DXT5A:
	case d3d9::D3DFMT_LIN_DXT5A:
	case d3d9::D3DFMT_DXN:
	case d3d9::D3DFMT_LIN_DXN:
		{
			bpp = 1;
			int32_t remainW = width % 128;
			int32_t remainH = height % 128;
			if (remainW != 0)
			{
				width = width + (128 - remainW);
			}
			if (remainH != 0)
			{
				height = height + (128 - remainH);
			}
		}
	break;
	case d3d9::D3DFMT_A8R8G8B8:
	case d3d9::D3DFMT_LIN_A8R8G8B8:
	case d3d9::D3DFMT_A8B8G8R8:
	case d3d9::D3DFMT_LIN_A8B8G8R8:
	case d3d9::D3DFMT_X8R8G8B8:
	case d3d9::D3DFMT_LIN_X8R8G8B8:
		{
			bpp = 4;
			int multiple = 16;
			if (!activeTex->isPinataTex)
			{
				multiple = 64;
			}
			int32_t remainW = width % multiple;
			int32_t remainH = height % multiple;
			if (remainW != 0)
			{
				width = width + (multiple - remainW);
			}
			if (remainH != 0)
			{
				height = height + (multiple - remainH);
			}
			printf("%d %d -> %d %d\n",remainW, remainH, width, height);
			stbi_flip_vertically_on_write(false);
		}
	break;
	}

	int32_t chunkSize = (width * height) * bpp;

	if (activeTex->headerSect.gpuOffsTablePos == 0) {
		chunkSize = bundleFile.V36Bundle->sectionTable.fileInfos[sectGpu].size;
	}
	
	int frameCount = 1;
	if (activeTex->isPinataTex)
	{
		chunkSize = activeTex->pinataTexture.sizeOfOneFrame;
		frameCount = activeTex->pinataTexture.numFrames;
	}
	
	
	for (int32_t i = 0; i < frameCount; i++) {
		memset(filePath, 0, 128);
		sprintf(filePath, "%s/%s_%03d.png", exportPath, baseLabel, i + 1);
		PRINT("Export image %s_%03d.png to %s.\n", baseLabel, i, exportPath);

		char* texData = (char*)malloc(chunkSize);
		memset(texData, 0, chunkSize);
		if (!activeTex->isPinataTex)
		{
			memcpy(texData, gpuSect + activeTex->headerSect.gpuOffsTable[i], chunkSize);
		}
		else
		{
			memcpy(texData, gpuSect + (chunkSize * i), chunkSize);
		}

		unsigned char* imgData = nullptr;

		imgData = GetRawImageData_Xenon(texData, width, height, format);
		
		stbi_flip_vertically_on_write(false);
		int imageWidth = activeTex->headerSect.mipOffset == -1 ? activeTex->headerSect.width : activeTex->headerSect.width / 2;
		int imageHeight = activeTex->headerSect.mipOffset == -1 ? activeTex->headerSect.height : activeTex->headerSect.height / 2;
		int32_t success = stbi_write_png(filePath, imageWidth, imageHeight, 4, imgData, imageWidth * 4);

		if (success == 1) {
			PRINT("Image has been successfully exported.\n");
		}
		else {
			ASSERT("An error occured while trying to export the image. Error Code 0x%08x.\n", success);
		}
		
		if (texData != nullptr)
		{
			free(texData);
		}
		delete[] imgData;
	}

	free(gpuSect);
}

/// <summary>
/// Handles the functionality of the Loctext Editor window.
/// </summary>
static void DisplaySaveEditorBaseWindow() {
	if (ImGui::Begin("Save Editor", &imGuiWindowInfo.showSaveEditor, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_MenuBar)) {
		if (ImGui::BeginMenuBar())
		{
			bool clearActive = activeSave != nullptr;

			if (ImGui::BeginMenu("File"))
			{
				if (ImGui::MenuItem("Load From File")) {
					openLoadSaveFile();
				}

				if (ImGui::MenuItem("Save", NULL, false, clearActive)) {
				}
				if (ImGui::MenuItem("Save as New", NULL, false, clearActive)) {
				}
				ImGui::Separator();
				if (ImGui::MenuItem("Clear", NULL, false, clearActive)) {
					if (activeSave != nullptr) {
						delete activeSave;
						activeSave = nullptr;
					}
				}
				ImGui::EndMenu();
			}
			if (ImGui::BeginMenu("Edit"))
			{
				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}

		ImGui::Text("This is for Nuts & Bolts only");

		if (activeSave != nullptr) {
			ImGui::Text("Simplified provides a easy way to modify key values. This is the recommended option.");
			ImGui::Text("Advanced is not recommended unless you know what you're doing, as this provides every available value.");

			if (ImGui::TreeNode("Simplified")) {
				if (ImGui::TreeNode("Global")) {
					int32_t jiggyCount = activeSave->GetGameCounter(57);
					ImGui::InputScalar("Jiggies Banked", ImGuiDataType_U32, &jiggyCount);
					activeSave->SetGameCounter(jiggyCount, 57);

					int32_t jiggyCount_NA = activeSave->GetGameCounter(61);
					ImGui::InputScalar("Jiggies Won - NA", ImGuiDataType_U32, &jiggyCount_NA);
					activeSave->SetGameCounter(jiggyCount_NA, 61);

					int32_t jiggyCount_CPU = activeSave->GetGameCounter(59);
					ImGui::InputScalar("Jiggies Won - CPU", ImGuiDataType_U32, &jiggyCount_CPU);
					activeSave->SetGameCounter(jiggyCount_CPU, 59);

					int32_t jiggyCount_Banjoland = activeSave->GetGameCounter(58);
					ImGui::InputScalar("Jiggies Won - Banjoland", ImGuiDataType_U32, &jiggyCount_Banjoland);
					activeSave->SetGameCounter(jiggyCount_Banjoland, 58);

					int32_t jiggyCount_WeirdWest = activeSave->GetGameCounter(65);
					ImGui::InputScalar("Jiggies Won - Weird West", ImGuiDataType_U32, &jiggyCount_WeirdWest);
					activeSave->SetGameCounter(jiggyCount_WeirdWest, 65);

					int32_t jiggyCount_Jiggosseum = activeSave->GetGameCounter(66);
					ImGui::InputScalar("Jiggies Won - Jiggosseum", ImGuiDataType_U32, &jiggyCount_Jiggosseum);
					activeSave->SetGameCounter(jiggyCount_Jiggosseum, 66);

					int32_t jiggyCount_ToT = activeSave->GetGameCounter(63);
					ImGui::InputScalar("Jiggies Won - Terrarium of Terror", ImGuiDataType_U32, &jiggyCount_ToT);
					activeSave->SetGameCounter(jiggyCount_ToT, 63);

					int32_t jiggyCount_SM = activeSave->GetGameCounter(62);
					ImGui::InputScalar("Jiggies Won - Spiral Mountain", ImGuiDataType_U32, &jiggyCount_SM);
					activeSave->SetGameCounter(jiggyCount_SM, 62);

					int32_t jiggyCount_JR = activeSave->GetGameCounter(60);
					ImGui::InputScalar("Jiggies Won - Jolly Dodger", ImGuiDataType_U32, &jiggyCount_JR);
					activeSave->SetGameCounter(jiggyCount_JR, 60);

					int32_t jiggyCount_TT = activeSave->GetGameCounter(64);
					ImGui::InputScalar("Jiggies Won - Trophy Thomas", ImGuiDataType_U32, &jiggyCount_TT);
					activeSave->SetGameCounter(jiggyCount_TT, 64);
					ImGui::TreePop();
				}
				if (ImGui::TreeNode("Showdown Town")) {
					bool tmpVal = activeSave->GetNormalGameFlag(37);
					//printf("%d %d %d | ", 37, 37 % 8, 37 / 8);
					ImGui::Checkbox("Always Set", &tmpVal);
					activeSave->SetNormalGameFlag(tmpVal, 37);
					ImGui::TreePop();
				}
				ImGui::TreePop();
			}

			if (ImGui::TreeNode("Advanced")) {
				if (ImGui::TreeNode("Normal Game Flags")) {
					int32_t idx = 0;
					for (int32_t i = 0; i < activeSave->gameFlagNormalByteCount; i++) {
						ImGui::PushID(i);

						DisplayFlagByteValues(&activeSave->gameFlagNormalArr[i], idx, NORMAL_GAME_FLAG_COUNT, NormalGameFlagNames);
						idx += 8;

						ImGui::PopID();
					}
					ImGui::TreePop();
				}

				if (ImGui::TreeNode("Global Game Flags")) {
					int32_t idx = 0;
					for (int32_t i = 0; i < activeSave->gameFlagGlobalByteCount; i++) {
						ImGui::PushID(i);

						DisplayFlagByteValues(&activeSave->gameFlagGlobalArr[i], idx, GLOBAL_GAME_FLAG_COUNT, GlobalGameFlagNames);
						idx += 8;

						ImGui::PopID();
					}
					ImGui::TreePop();
				}

				if (ImGui::TreeNode("Volatile Game Flags")) {
					int32_t idx = 0;
					for (int32_t i = 0; i < activeSave->gameFlagVolatileByteCount; i++) {
						ImGui::PushID(i);

						DisplayFlagByteValues(&activeSave->GameFlagVolatileArr[i], idx, VOLATILE_GAME_FLAG_COUNT, VolatileGameFlagNames);
						idx += 8;

						ImGui::PopID();
					}
					ImGui::TreePop();
				}

				if (ImGui::TreeNode("Game Counters")) {
					for (int32_t i = 0; i < activeSave->gameCounterCount; i++) {
						ImGui::PushID(i);

						if (ImGui::TreeNode(GameCounterNames[i])) {
							ImGui::Text("ID %d", i);
							ImGui::InputScalar("Value", ImGuiDataType_U32, &activeSave->gameCountersArr[i]);
							if (strstr(GameCounterNames[i], "Timer")) {
								ImGui::SameLine();
								ImGui::Text("(%02d:%02d:%02d)", (activeSave->gameCountersArr[i] / 3600000) % 60, ((activeSave->gameCountersArr[i] / 1000) / 60) % 60, (activeSave->gameCountersArr[i] / 1000) % 60);
							}
							ImGui::TreePop();
						}

						ImGui::PopID();
					}
					ImGui::TreePop();
				}
				
				ImGui::TreePop();
			}
		}
		ImGui::End();
	}
}

static void DisplayFlagByteValues(char* flag, int32_t idx, int32_t count, const char** nameArr) {
	bool flag1 = (*flag & 0x1) != 0;
	bool flag2 = (*flag & 0x2) != 0;
	bool flag3 = (*flag & 0x4) != 0;
	bool flag4 = (*flag & 0x8) != 0;
	bool flag5 = (*flag & 0x10) != 0;
	bool flag6 = (*flag & 0x20) != 0;
	bool flag7 = (*flag & 0x40) != 0;
	bool flag8 = (*flag & 0x80) != 0;

	char newFlag = 0;

	for (int32_t k = 0; k < 8; k++) {
		if (idx + k >= count) break;

		if (ImGui::TreeNode(nameArr[idx + k])) {
			switch (k) {
			case 0:
				ImGui::Checkbox("Value", &flag1);
				break;
			case 1:
				ImGui::Checkbox("Value", &flag2);
				break;
			case 2:
				ImGui::Checkbox("Value", &flag3);
				break;
			case 3:
				ImGui::Checkbox("Value", &flag4);
				break;
			case 4:
				ImGui::Checkbox("Value", &flag5);
				break;
			case 5:
				ImGui::Checkbox("Value", &flag6);
				break;
			case 6:
				ImGui::Checkbox("Value", &flag7);
				break;
			case 7:
				ImGui::Checkbox("Value", &flag8);
				break;
			}

			ImGui::TreePop();
		}
	}

	newFlag = newFlag | flag1;
	newFlag = newFlag | flag2 << 1;
	newFlag = newFlag | flag3 << 2;
	newFlag = newFlag | flag4 << 3;
	newFlag = newFlag | flag5 << 4;
	newFlag = newFlag | flag6 << 5;
	newFlag = newFlag | flag7 << 6;
	newFlag = newFlag | flag8 << 7;

	if (*flag != newFlag) {
		printf("%02hhx\n", newFlag);
		*flag = newFlag;
	}
}

static void openLoadSaveFile() {
	imGuiWindowInfo.saveFilePath = new char[MAX_PATH];

	if (NFD_OpenDialog(&imGuiWindowInfo.saveFilePath, NULL, 0, NULL) == NFD_OKAY) {
		std::ifstream is(imGuiWindowInfo.saveFilePath, std::ifstream::binary);

		if (!is.is_open()) {
			printf("An error occured while trying to open the file for reading.\n");
			return;
		}

		is.seekg(0, is.end);
		int32_t len = is.tellg();
		is.seekg(0, is.beg);

		char* fileData = (char*)malloc(len);

		is.read(fileData, len);

		is.close();

		printf("Loading save from file \"%s\"\n", imGuiWindowInfo.saveFilePath);
		activeSave = new SaveData();
		activeSave->LoadSaveFile(fileData);

		free(fileData);
	}
	else {
	}
}

/// <summary>
/// Loads a font from the resource file and loads it into the ImGui font atlas.
/// </summary>
/// <param name="resourceName">The ID of the resource as is defined in the resource file.</param>
/// <param name="resourceType">The type of the resource.</param>
/// <param name="extraScale">Optional. Extra scaling to apply to the font if needed.</param>
/// <returns>A pointer to the created ImFont object.</returns>
static ImFont* LoadResourceFont(int32_t resourceName, const wchar_t* resourceType, float extraScale = 1) {
	HRESULT hr = S_OK;

	// Resource management.
	HRSRC imageResHandle = NULL;
	HGLOBAL imageResDataHandle = NULL;
	unsigned char* pImageFile = NULL;
	DWORD imageFileSize = 0;

	// Locate the resource in the application's executable.
	imageResHandle = FindResource(
		NULL,             // This component.
		MAKEINTRESOURCE(resourceName),   // Resource name.
		resourceType);        // Resource type.

	hr = (imageResHandle ? S_OK : E_FAIL);

	// Load the resource to the HGLOBAL.
	if (SUCCEEDED(hr)) {
		imageResDataHandle = LoadResource(NULL, imageResHandle);
		hr = (imageResDataHandle ? S_OK : E_FAIL);
	}
	else {
		PRINT("Failed to find resource.\n");
	}

	// Lock the resource to retrieve memory pointer.
	if (SUCCEEDED(hr)) {
		pImageFile = (unsigned char*)LockResource(imageResDataHandle);
		hr = (pImageFile ? S_OK : E_FAIL);
	}
	else {
		PRINT("Failed to load resource.\n");
	}

	// Calculate the size.
	if (SUCCEEDED(hr)) {
		imageFileSize = SizeofResource(NULL, imageResHandle);
		hr = (imageFileSize ? S_OK : E_FAIL);
	}
	else {
		PRINT("Failed to lock resource.\n");
	}

	ImFontConfig cfg;
	cfg.ExtraSizeScale = extraScale; // Extra scaling is needed for the pick of font for Japanese and Korean characters (Noto Sans).
	cfg.MergeMode = true;

	PRINT("%d\n", (int)imageFileSize);

	void* fontFile = ImGui::MemAlloc((int)imageFileSize);
	memcpy(fontFile, pImageFile, imageFileSize);

	// Calculate the size.
	if (SUCCEEDED(hr)) {
		UnlockSegment(imageResDataHandle);
		FreeResource(imageResDataHandle);
	}
	else {
		PRINT("Failed to lock resource.\n");
	}

	return ImGui::GetIO().Fonts->AddFontFromMemoryTTF(fontFile, (int)imageFileSize, 0.f, &cfg);
}

static unsigned char* GetRawImageData_Base(char* data, int32_t width, int32_t height, int32_t type) {
	int32_t internalType = GL_UNSIGNED_BYTE;
	int32_t format = GL_RGBA;
	int32_t imageSize = 0;
	bool isFormatSupported = false;
	unsigned char* imageData = nullptr;

	switch (type) {
	case d3d8::D3DFMT_L8:
	case d3d8::D3DFMT_LIN_L8: {
		printf("Image Format: L8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_R8;
		isFormatSupported = true;
		}
		break;
	case d3d8::D3DFMT_AL8:
	case d3d8::D3DFMT_LIN_AL8: {
		printf("Image Format: AL8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_R8;
		isFormatSupported = true;
		}
		break;
	case d3d8::D3DFMT_G8B8:
	case d3d8::D3DFMT_LIN_G8B8: {
		printf("Image Format: G8B8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_RG8;
		isFormatSupported = true;
	}
		break;
	case d3d8::D3DFMT_R8B8:
	case d3d8::D3DFMT_LIN_R8B8: {
		printf("Image Format: R8B8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_RG8;
		isFormatSupported = true;
	}
							  break;
	case d3d8::D3DFMT_DXT1: {
		printf("Image Format: DXT1\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];

		squish::DecompressImage(imageData, width, height, data, squish::kDxt1);

		isFormatSupported = true;
		}
		break;
	case d3d8::D3DFMT_DXT3: {
		printf("Image Format: DXT3\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];

		squish::DecompressImage(imageData, width, height, data, squish::kDxt3);
		isFormatSupported = true;
		}
		break;
	case d3d8::D3DFMT_DXT5: {
		printf("Image Format: DXT5\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];

		squish::DecompressImage(imageData, width, height, data, squish::kDxt5);
		isFormatSupported = true;
		}
		break;
	case d3d8::D3DFMT_B8G8R8A8:
	case d3d8::D3DFMT_LIN_B8G8R8A8: {
		printf("Image Format: B8G8R8A8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_BGRA;
		isFormatSupported = true;
		}
		break;
	case d3d8::D3DFMT_A8L8:
	case d3d8::D3DFMT_LIN_A8L8: {
		printf("Image Format: A8L8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_RG8;
		isFormatSupported = true;
		}
		break;
	case d3d8::D3DFMT_A8B8G8R8:
	case d3d8::D3DFMT_LIN_A8B8G8R8: {
		printf("Image Format: A8B8G8R8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_RGBA;
		stbi__abgr_to_rgba(imageData, width, height, 4);
		isFormatSupported = true;
	}
		break;
	case d3d8::D3DFMT_A8R8G8B8:
	case d3d8::D3DFMT_LIN_A8R8G8B8: {
		printf("Image Format: A8R8G8B8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_RGBA;
		stbi__bgra_to_rgba(imageData, width, height, 4);
		isFormatSupported = true;
	}
		break;
	case d3d8::D3DFMT_R8G8B8A8:
	case d3d8::D3DFMT_LIN_R8G8B8A8: {
		printf("Image Format: R8G8B8A8\n");
		printf("Image Size: %d\n", (width * height) * 4);

		imageData = new unsigned char[(width * height) * 4];
		memcpy(imageData, data, (width * height) * 4);

		format = GL_RGBA8;
		isFormatSupported = true;
		}
		break;
	}

	if (!isFormatSupported) {
		printf("Provided texture format (%d) for Ghoulies is not supported or has not been implemented.\n", type);
		return 0;
	}

	return imageData;
}

static unsigned char* GetRawImageData_Xenon(char* data, int32_t width, int32_t height, int32_t type) {
	bool isFormatSupported = false;
	unsigned char* imageData = nullptr;

	switch (type)
	{
	case d3d9::D3DFMT_DXT1:
	case d3d9::D3DFMT_LIN_DXT1:
		{
			if (type == d3d9::D3DFMT_DXT1) {
				printf("Image Format: DXT1\n");
			}
			else {
				printf("Image Format: Linear DXT1\n");
			}
			printf("Image Size: %d\n", (width * height) * 4);
			imageData = new unsigned char[(width * height) * 4];
			stbi__endian_swap(data, width / 2, height / 2, 2);

			if (type == d3d9::D3DFMT_DXT1) {
				unsigned char* linTex = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
				squish::DecompressImage(imageData, width, height, linTex, squish::kDxt1);
			}
			else {
				squish::DecompressImage(imageData, width, height, data, squish::kDxt1);
			}

			isFormatSupported = true;
		}
	break;
	case d3d9::D3DFMT_DXT3:
	case d3d9::D3DFMT_LIN_DXT3:
	case d3d9::D3DFMT_DXT3A:
	case d3d9::D3DFMT_LIN_DXT3A:
		{
		    if (type == d3d9::D3DFMT_DXT3 || type == d3d9::D3DFMT_DXT3A) {
				printf("Image Format: DXT3\n");
			}
			else {
				printf("Image Format: Linear DXT3\n");
			}
			printf("Image Size: %d\n", (width * height) * 4);

			imageData = new unsigned char[(width * height) * 4];
			stbi__endian_swap(data, width, height / 2, 2);

			if (type == d3d9::D3DFMT_DXT3 || type == d3d9::D3DFMT_DXT3A) {
				unsigned char* linTex = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
				squish::DecompressImage(imageData, width, height, linTex, squish::kDxt3);
			}
			else {
				squish::DecompressImage(imageData, width, height, data, squish::kDxt3);
			}

			isFormatSupported = true;
		}
	break;
	case d3d9::D3DFMT_DXT5:
	case d3d9::D3DFMT_LIN_DXT5:
	case d3d9::D3DFMT_DXN:
	case d3d9::D3DFMT_LIN_DXN:
		{
			if (type == d3d9::D3DFMT_DXT5 || type == d3d9::D3DFMT_DXN) {
				printf("Image Format: DXT5\n");
			}
			else {
				printf("Image Format: Linear DXT5\n");
			}
			printf("Image Size: %d\n", (width * height) * 4);

			imageData = new unsigned char[(width * height) * 4];
			stbi__endian_swap(data, width, height / 2, 2);

			if (type == d3d9::D3DFMT_DXT5 || type == d3d9::D3DFMT_DXN) {
				unsigned char* linTex = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
				squish::DecompressImage(imageData, width, height, linTex, squish::kDxt5);
			}
			else {
				squish::DecompressImage(imageData, width, height, data, squish::kDxt5);
			}

			isFormatSupported = true;
		}
	break;
	case d3d9::D3DFMT_A8R8G8B8:
	case d3d9::D3DFMT_LIN_A8R8G8B8:
	case d3d9::D3DFMT_X8R8G8B8:
	case d3d9::D3DFMT_LIN_X8R8G8B8:
	case d3d9::D3DFMT_A8B8G8R8:
	case d3d9::D3DFMT_LIN_A8B8G8R8:
		{
			printf("Image Size: %d\n", (width * height) * 4);

			if (type == d3d9::D3DFMT_A8R8G8B8 || type == d3d9::D3DFMT_X8R8G8B8 || type == d3d9::D3DFMT_A8B8G8R8) {
				imageData = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
			}
			else {
				imageData = new unsigned char[(width * height) * 4];
				memcpy(imageData, data, (width * height) * 4);
			}

			isFormatSupported = true;
		}
	break;
	}

	if (!isFormatSupported) {
		printf("Provided texture format (%d) for X360 is not supported or has not been implemented.\n", type);
		return 0;
	}

	return imageData;
}

static GLuint LoadImageFromData_Base(char* data, int32_t width, int32_t height, int32_t type) {
	GLuint tex = -1;

	int32_t internalType = GL_UNSIGNED_BYTE;
	int32_t format = GL_RGBA;
	int32_t imageSize = 0;
	unsigned char* imageData = GetRawImageData_Base(data, width, height, type);

	if (type == d3d8::D3DFMT_B8G8R8A8 || type == d3d8::D3DFMT_LIN_B8G8R8A8) {
		
		format = GL_BGRA;
	}

	if (imageData == nullptr) {
		printf("Provided texture format for Ghoulies is not supported or has not been implemented.\n");
		return 0;
	}

	tex = LoadImageFromData(imageData, width, height, format, internalType);

	return tex;
}

static GLuint LoadImageFromData_Pinata(char* data, int32_t width, int32_t height, int32_t type) {
	GLuint tex = -1;

	int32_t internalType = GL_UNSIGNED_BYTE;
	int32_t internalFormat = GL_RGBA;
	int32_t imageSize = 0;

	int32_t finWidth = width;
	int32_t finHeight = height;

	switch (type)
	{
	case d3d9::D3DFMT_DXT1:
	case d3d9::D3DFMT_LIN_DXT1:
	case d3d9::D3DFMT_DXT3:
	case d3d9::D3DFMT_LIN_DXT3:
	case d3d9::D3DFMT_DXT3A:
	case d3d9::D3DFMT_LIN_DXT3A:
	case d3d9::D3DFMT_DXT5:
	case d3d9::D3DFMT_LIN_DXT5:
	case d3d9::D3DFMT_DXT5A:
	case d3d9::D3DFMT_LIN_DXT5A:
	case d3d9::D3DFMT_DXN:
	case d3d9::D3DFMT_LIN_DXN:
	{
		int32_t remainW = width % 128;
		int32_t remainH = height % 128;
		if (remainW != 0)
		{
			finWidth = width + (128 - remainW);
		}
		if (remainH != 0)
		{
			finHeight = height + (128 - remainH);
		}
		printf("%d %d -> %d %d\n", remainW, remainH, finWidth, finHeight);
	}
	break;
	case d3d9::D3DFMT_A8R8G8B8:
	case d3d9::D3DFMT_LIN_A8R8G8B8:
	case d3d9::D3DFMT_A8B8G8R8:
	case d3d9::D3DFMT_LIN_A8B8G8R8:
	case d3d9::D3DFMT_X8R8G8B8:
	case d3d9::D3DFMT_LIN_X8R8G8B8:
	{
		int multiple = 16;
		if (!activeTex->isPinataTex)
		{
			multiple = 64;
		}
		int32_t remainW = width % multiple;
		int32_t remainH = height % multiple;
		if (remainW != 0)
		{
			finWidth = width + (multiple - remainW);
		}
		if (remainH != 0)
		{
			finHeight = height + (multiple - remainH);
		}
		printf("%d %d -> %d %d\n", remainW, remainH, finWidth, finHeight);
	}
	break;
	}

	unsigned char* imageData = GetRawImageData_Xenon(data, finWidth, finHeight, type);

	if (imageData == nullptr) {
		printf("A problem happened while getting the raw image data.\n");
		return -1;
	}

	switch (type) {
	case d3d9::D3DFMT_LIN_DXT3A:
	case d3d9::D3DFMT_LIN_A8R8G8B8:
		{
			internalFormat = GL_RGBA8;
		}
		break;
	case d3d9::D3DFMT_LIN_G8R8:
		{
			internalFormat = GL_RG8;
		}
		break;
	}

	tex = LoadImageFromData(imageData, finWidth, finHeight, internalFormat, internalType);

	return tex;
}

static GLuint LoadImageFromData_Banjo(char* data, int32_t width, int32_t height, int32_t type, int32_t isSwizzled) {
	GLuint tex = -1;

	int32_t internalType = GL_UNSIGNED_BYTE;
	int32_t format = GL_RGBA;
	int32_t imageSize = 0;
	bool isFormatSupported = false;
	unsigned char* imageData = nullptr;

	try {
		// The order needs to be Endian Swap -> Deswizzle -> Decompress or Adjust the Texture -> Load Texture.
		switch (type)
		{
		case d3d9::D3DFMT_DXT1:
		case d3d9::D3DFMT_LIN_DXT1:
			{
				printf("Image Format: DXT1\n");
				printf("Image Size: %d\n", (width * height) * 4);
				imageData = new unsigned char[(width * height) * 4];
				stbi__endian_swap(data, width, height / 2, 2);

				if (type == d3d9::D3DFMT_DXT1) {
					unsigned char* linTex = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
					squish::DecompressImage(imageData, width, height, linTex, squish::kDxt1);
				}
				else {
					squish::DecompressImage(imageData, width, height, data, squish::kDxt1);
				}

				isFormatSupported = true;
			}
		break;
		case d3d9::D3DFMT_DXT3:
		case d3d9::D3DFMT_LIN_DXT3:
			{
				printf("Image Format: DXT3\n");
				printf("Image Size: %d\n", (width * height) * 4);

				imageData = new unsigned char[(width * height) * 4];
				stbi__endian_swap(data, width, height / 2, 2);

				if (type == d3d9::D3DFMT_DXT3) {
					unsigned char* linTex = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
					squish::DecompressImage(imageData, width, height, linTex, squish::kDxt3);
				}
				else {
					squish::DecompressImage(imageData, width, height, data, squish::kDxt3);
				}

				isFormatSupported = true;
			}
		break;
		case d3d9::D3DFMT_DXT5:
		case d3d9::D3DFMT_LIN_DXT5:
			{
				printf("Image Format: DXT5\n");
				printf("Image Size: %d\n", (width * height) * 4);

				imageData = new unsigned char[(width * height) * 4];
				stbi__endian_swap(data, width, height / 2, 2);

				if (type == d3d9::D3DFMT_DXT5) {
					unsigned char* linTex = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
					squish::DecompressImage(imageData, width, height, linTex, squish::kDxt5);
				}
				else {
					squish::DecompressImage(imageData, width, height, data, squish::kDxt5);
				}

				isFormatSupported = true;
			}
		break;
		case d3d9::D3DFMT_A8R8G8B8:
		case d3d9::D3DFMT_LIN_A8R8G8B8:
		case d3d9::D3DFMT_X8R8G8B8:
		case d3d9::D3DFMT_LIN_X8R8G8B8:
		case d3d9::D3DFMT_A8B8G8R8:
		case d3d9::D3DFMT_LIN_A8B8G8R8:
			{
				printf("Image Size: %d\n", (width * height) * 4);
				format = GL_RGBA8;

				if (type == d3d9::D3DFMT_A8R8G8B8 || type == d3d9::D3DFMT_X8R8G8B8 || type == d3d9::D3DFMT_A8B8G8R8) {
					imageData = d3d9::ModifyLinearTexture((unsigned char*)data, width, height, type, true);
				}
				else {
					imageData = new unsigned char[(width * height) * 4];
					memcpy(imageData, data, (width * height) * 4);
				}
				
				if (type == d3d9::D3DFMT_A8B8G8R8 || type == d3d9::D3DFMT_LIN_A8B8G8R8)
				{
					format = GL_BGRA;
				}

				isFormatSupported = true;
			}
		break;
		}

		if (!isFormatSupported) {
			PRINT("Provided texture format for Banjo-Kazooie: Nuts & Bolts is not supported or has not been implemented. Type %d (%02X).\n", type, type);
			return 0;
		}

		tex = LoadImageFromData(imageData, width, height, format, internalType);
	}
	catch (int32_t err) {
		PRINT("An error occured while processing the texture. Error code %d.\n", err);
	}

	return tex;
}

static GLuint LoadImageFromData(unsigned char* data, int32_t width, int32_t height,int32_t format, int32_t type) {
	GLuint tex = -1;

	try {
		glGenTextures(1, &tex);

		glBindTexture(GL_TEXTURE_2D, tex);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, type, data);

		glBindTexture(GL_TEXTURE_2D, 0);
	}
	catch (int32_t err){
		PRINT("An error occured while creating/binding the texture. Error code %d.\n", err);
	}

	return tex;
}

/// <summary>
/// Loads an image from the resource file and loads it for use.
/// </summary>
/// <param name="resourceName"></param>
/// <param name="resourceType"></param>
/// <returns>If successful, the target of the texture.</returns>
static GLuint LoadResourceImage(int32_t resourceName, const wchar_t* resourceType) {
	HRESULT hr = S_OK;

	// Resource management.
	HRSRC imageResHandle = NULL;
	HGLOBAL imageResDataHandle = NULL;
	unsigned char* pImageFile = NULL;
	DWORD imageFileSize = 0;

	// Locate the resource in the application's executable.
	imageResHandle = FindResource(
		NULL,             // This component.
		MAKEINTRESOURCE(resourceName),   // Resource name.
		resourceType);        // Resource type.

	hr = (imageResHandle ? S_OK : E_FAIL);

	// Load the resource to the HGLOBAL.
	if (SUCCEEDED(hr)) {
		imageResDataHandle = LoadResource(NULL, imageResHandle);
		hr = (imageResDataHandle ? S_OK : E_FAIL);
	}

	// Lock the resource to retrieve memory pointer.
	if (SUCCEEDED(hr)) {
		pImageFile = (unsigned char*)LockResource(imageResDataHandle);
		hr = (pImageFile ? S_OK : E_FAIL);
	}

	// Calculate the size.
	if (SUCCEEDED(hr)) {
		imageFileSize = SizeofResource(NULL, imageResHandle);
		hr = (imageFileSize ? S_OK : E_FAIL);
	}

	GLuint tex;
	int32_t w;
	int32_t h;
	int32_t comp;
	unsigned char* image = stbi_load_from_memory(pImageFile, imageFileSize, &w, &h, &comp, STBI_rgb_alpha);

	if (image == nullptr)
		throw(std::string("Failed to load texture"));

	glGenTextures(1, &tex);

	glBindTexture(GL_TEXTURE_2D, tex);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);

	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_image_free(image);

	return tex;
}

static GLFWimage LoadResourceImageToGLFWImage(int32_t resourceName, const wchar_t* resourceType) {
	HRESULT hr = S_OK;

	// Resource management.
	HRSRC imageResHandle = NULL;
	HGLOBAL imageResDataHandle = NULL;
	unsigned char* pImageFile = NULL;
	DWORD imageFileSize = 0;

	// Locate the resource in the application's executable.
	imageResHandle = FindResource(
		NULL,             // This component.
		MAKEINTRESOURCE(resourceName),   // Resource name.
		resourceType);        // Resource type.

	hr = (imageResHandle ? S_OK : E_FAIL);

	// Load the resource to the HGLOBAL.
	if (SUCCEEDED(hr)) {
		imageResDataHandle = LoadResource(NULL, imageResHandle);
		hr = (imageResDataHandle ? S_OK : E_FAIL);
	}

	// Lock the resource to retrieve memory pointer.
	if (SUCCEEDED(hr)) {
		pImageFile = (unsigned char*)LockResource(imageResDataHandle);
		hr = (pImageFile ? S_OK : E_FAIL);
	}

	// Calculate the size.
	if (SUCCEEDED(hr)) {
		imageFileSize = SizeofResource(NULL, imageResHandle);
		hr = (imageFileSize ? S_OK : E_FAIL);
	}

	GLuint tex;
	int32_t w;
	int32_t h;
	int32_t comp;
	unsigned char* image = stbi_load_from_memory(pImageFile, imageFileSize, &w, &h, &comp, STBI_rgb_alpha);

	if (image == nullptr)
		throw(std::string("Failed to load texture"));

	GLFWimage img;
	img.height = h;
	img.width = w;
	img.pixels = image;

	return img;
}

int32_t DetermineFileType(const char* fileName) {
	if (fileName == nullptr || fileName[0] == '\0') return SupportedFileType::NONE;
	if (std::filesystem::is_directory(fileName)) {
		return SupportedFileType::FOLDER_GROUP;
	}

	FILE* file = fopen(fileName, "rb");

	unsigned short val = 0;
	fread(&val, 2, 1, file);

	fseek(file, 0, SEEK_SET);

	PRINT("%04X\n", val);

	if (val == 0xF50F) { // Failsafe until we can reverse engineer the Xbox 360 specific compression.
		fclose(file);
		char* path = getenv("PATH");

		int ret = 1;
		// If we have the Xbox 360 SDK installed already, then we can fire off a command to decompress it through that for now (I do not supply it here.)
		if (strstr(path, "Microsoft Xbox 360 SDK"))
		{
			char commandBuf[1024] = { 0 };
			sprintf(commandBuf, "xbdecompress \"%s\" \"%s_decompressed\"", currentFileName, currentFileName);
			ret = std::system(commandBuf);
		}
		printf("%d\n", ret);

		// If we fail (or we just don't have the SDK installed) then end it here.
		if (ret != 0)
		{
			CloseLoadingPromptWidget();
			FireMessage("XBCompressed File", "The file provided was compressed with xbcompress.\nPlease run the file through xbdecompress first.\n", ErrorType_Info);
			return SupportedFileType::NONE;
		}

		// If everything goes right, then switch to our new file and continue.
		if (ret == 0)
		{
			strcat(currentFileName, "_decompressed");
			file = fopen(currentFileName, "rb");
		}
	}

	if(file == nullptr) return SupportedFileType::NONE;

	int type = SupportedFileType::NONE;

	// This should take priority over the bundle code.
	if (strstr(fileName, "debug_hash.bin") != nullptr || strstr(fileName, "debug_pack.bin") != nullptr) {
		return SupportedFileType::PINATA_DBBUNDLE;
	}

	char header[20];
	fread(header, 1, 20, file);

	// Preliminary Checks
	if (BundleSupport::IsValidBundleHeader(header)) {
		fclose(file);

		return BundleSupport::GetVersionFromBundleHeader(header);
	}	

	if (LoctextFile::IsValidLoctextFile(header)) {
		fclose(file);

		return SupportedFileType::LOCTEXT;
	}

	// Do some additional checks if it isn't a regular bundle file.
	if (strstr(fileName, ".rpk") != nullptr) {
		type = SupportedFileType::RR_RPK;
	}
	if (strstr(fileName, ".bnl") != nullptr) { 
		type = SupportedFileType::GHOUL_BUNDLE;
	}
	if (strstr(fileName, ".pkg") != nullptr) {
		type = SupportedFileType::PINATA_PKG;
	}

	if (type != SupportedFileType::NONE) {
		fclose(file);
		return type;
	}

	// Games without an ASCII identifier or a filename.

	int32_t valType = 0;
	int32_t sectCount = 0;

	fseek(file, 0, SEEK_SET);

	fread(&valType, 1, 4, file);
	fseek(file, 0xC, SEEK_SET);
	fread(&sectCount, 1, 4, file);

	if (sectCount == 2 && (valType > 0 && valType <= 29)) {
		type = SupportedFileType::GHOUL_DEMAND;
	}

	int32_t version = 0;
	int32_t entrySize = 0;

	fseek(file, 0, SEEK_SET);
	fread(&version, 1, 4, file);
	fread(&entrySize, 1, 4, file);

	version = flipEndian(version);
	entrySize = flipEndian(entrySize);

	if ((version == STREAMBUNDLE_IDENTIFIER_NOVVERSION || version == STREAMBUNDLE_IDENTIFIER_SEPT18VERSION || version == STREAMBUNDLE_IDENTIFIER_SEPT20VERSION) && entrySize == 0xC) {
		type = SupportedFileType::STREAMEDBUNDLE;
	}

	if (version == STREAMBUNDLE_IDENTIFIER_KS2VERSION && entrySize == 0x20) {
		type = SupportedFileType::STREAMEDBUNDLE;
	}

	fclose(file);
	return type;
}

void DetermineAndLoadFileType(const char* fileName) {
	if (fileName == nullptr || fileName[0] == '\0') {
		CloseLoadingPromptWidget();
		FireMessage("Bad Filename", "The filename provided is bad.", ErrorType_Info);
		return;
	}

	int type = DetermineFileType(fileName);

	if (type == SupportedFileType::NONE) {
		CloseLoadingPromptWidget();
		FireMessage("Unsupported File", "The given file does not appear to be a supported format.", ErrorType_Info);
		return;
	}

	// If we've identified a format, clear any active file and begin loading.
	if (fileType != NONE) {
		disposeAndCloseActiveFile();
	}

	SetupLoadingPromptWidget(PROMPTLOADINGFILE_GENERIC);


	// We only need the path if we're reading a DB file.
	if (type == SupportedFileType::PINATA_DBBUNDLE) {
		const char* endPtr = strrchr(fileName, '\\');

		if (endPtr == nullptr) {
			CloseLoadingPromptWidget();
			FireMessage("Bad Filename", "The filename provided is likely relative. An absolute path is needed.", ErrorType_Warn);
			return;
		}

		size_t fileNameLen = strlen(endPtr + 1);
		size_t pathLen = strlen(fileName) - fileNameLen;
		strncpy(currentFileName, fileName, pathLen);
		currentFileName[pathLen] = '\0';
		printf("Given Path - %s\n", currentFileName);
	}
	else {
		strncpy(currentFileName, fileName, MAX_PATH);
	}

	switch (type) {
	case SupportedFileType::BUNDLEV26:
	case SupportedFileType::BUNDLEV31:
	case SupportedFileType::BUNDLEV36:
	case SupportedFileType::BUNDLEV40:
		std::thread(&readCaffFile).detach(); // Handles standard asset files and streamed bundles.
		return;
	case SupportedFileType::RR_RPK:
	case SupportedFileType::STREAMEDBUNDLE:
	case SupportedFileType::GHOUL_BUNDLE:
	case SupportedFileType::GHOUL_DEMAND:
	case SupportedFileType::PINATA_PKG:
	case SupportedFileType::PINATA_DBBUNDLE:
		std::thread(&readOtherSupportedFile, type).detach(); // Handles files from VP, Ghoulies and Rocket titles.
		return;
	case SupportedFileType::FOLDER_GROUP:
		std::thread(&readFolderLogicGroup, currentFileName).detach(); // Handles the folder group.
		return;
	case SupportedFileType::LOCTEXT:
		FILE* currentFile = fopen(fileName, "rb");

		if (ferror(currentFile) != 0) {
			printf("Error occured while trying to open the file.\n");
			return;
		}

		fseek(currentFile, 0L, SEEK_END);
		int32_t length = ftell(currentFile);
		fseek(currentFile, 0L, SEEK_SET);

		char* data = (char*)malloc(length);
		if (data == nullptr) {
			printf("Error occured while trying to allocate memory.\n");
			fclose(currentFile);
			return;
		}

		fread(data, sizeof(char), length, currentFile);

		fclose(currentFile);
		std::thread(&readExternalLoctextFile, data).detach(); // Handles the folder group.
		return;
	}
}

// GLFW

// Handles resizing the window
void framebuffer_size_callback(GLFWwindow* window, int32_t width, int32_t height)
{
	int xpos = 0;
	int ypos = 0;
	glfwGetWindowPos(window, &xpos, &ypos);
	glViewport(xpos, ypos, width, height);
}

void framebuffer_pos_callback(GLFWwindow* window, int xpos, int ypos) {
	int width = 0;
	int height = 0;
	glfwGetWindowSize(window, &width, &height);
	glViewport(xpos, ypos, width, height);
}

// Handles refreshing the window
void window_refresh_callback(GLFWwindow* window)
{
	drawWindow();

	glfwSwapBuffers(window);
	glFinish();
}

void processInput(GLFWwindow* window)
{
	// No clue why this was here.
	/*if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);*/
}

// Handles drag+drop callbacks
void drop_callback(GLFWwindow* window, int path_count, const char* paths[]) {
	if (path_count == 0) return;

	DetermineAndLoadFileType(paths[0]);
}