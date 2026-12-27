# SessionMgr (https://github.com/chcg/npp-session-manager), GPL v3 (license.txt).
# Source revision 407cded82e99c04537795246a7d201a3832fdd95.
npp_add_plugin(SessionMgr DLLMAIN
	src/ContextMenu.cpp src/DlgDelete.cpp src/DlgNew.cpp src/DlgRename.cpp src/DlgSessions.cpp src/DlgSettings.cpp src/DllMain.cpp src/Menu.cpp src/Properties.cpp src/SessionMgr.cpp src/Settings.cpp src/System.cpp src/Util.cpp src/xml/tinyxml2.cpp
	RC src/res/resource.rc)
target_include_directories(SessionMgr PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/src/res" "${CMAKE_CURRENT_SOURCE_DIR}/src/utf8" "${CMAKE_CURRENT_SOURCE_DIR}/src/xml")
