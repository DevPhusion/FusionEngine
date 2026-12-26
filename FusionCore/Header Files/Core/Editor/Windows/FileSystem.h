#pragma once
#include "../EditorWindow.h"
#include "../../Files/FileManager.h"
#include <string>
#include <vector>
#include <set>

struct SearchNode {
	FileSystemEntry entry;
	std::string nameLower;
	std::vector<SearchNode> children;
	bool visible = false;
};

class FileSystem : public EditorWindow
{
public:
	FileSystem(std::string name);
	FileSystem() = default;

	virtual void ProcessWindow();

private:
	void ProcessToolbar();
	void ProcessFilterBar();
	void ProcessEntries();
	void ProcessCreateFolderPopup();
	void ProcessCreateScriptPopup();
	void ProcessCreateScenePopup();
	void ProcessEntryContextMenu(const FileSystemEntry& entry);

	void DrawNode(const FileSystemEntry& entry, int depth, const SearchNode* searchNode = nullptr);

	void UpdateSearch();
	void BuildSearchIndex(SearchNode& node);
	bool ApplyFilter(SearchNode& node, const std::string& filterLower);

	void SelectPath(const std::string& virtualPath);
	void NavigateBack();
	void NavigateForward();
	void ExpandParentsOf(const std::string& virtualPath);

	void BeginRename(const std::string& virtualPath, const std::string& currentName);
	void CommitRename();
	void CancelRename();

	void MoveEntry(const std::string& sourceVirtualPath, const std::string& destDirVirtualPath);

	void AddFileToFolder(const std::string& folderVirtualPath);

	std::string GetParentVirtualPath(const std::string& virtualPath) const;
	
	void RequestOpenScene(const std::filesystem::path& absPath);
	void ProcessSceneVersionPopup();
	
	SearchNode searchRoot;
	std::string appliedFilter;    
	bool searchIndexDirty = true;

	bool sceneVersionPopupRequested = false;
	std::string pendingSceneOpenPath;
	std::string pendingSceneVersion = "unknown";
	bool pendingSceneHasVersion = false;

	std::string selectedPath;
	std::set<std::string> expandedPaths;

	std::vector<std::string> history;
	int historyIndex = -1;
	bool navigatingHistory = false;
	std::string pendingScrollTarget;

	std::string renamingPath;
	char renameBuf[128] = "";
	bool renameJustOpened = false;

	char filterBuf[128] = "";
	char pathDisplayBuf[256] = "";
	char newFolderNameBuf[128] = "";
	std::string newFolderTargetPath;
	bool newFolderPopupRequested = false;

	bool newScriptPopupRequested = false;
	std::string newScriptTargetPath;
	char newScriptNameBuf[128] = "";

	bool newScenePopupRequested = false;
	char newSceneNameBuf[128] = "";
	std::string newSceneTargetPath;

	int lastSeenGeneration = -1;
};