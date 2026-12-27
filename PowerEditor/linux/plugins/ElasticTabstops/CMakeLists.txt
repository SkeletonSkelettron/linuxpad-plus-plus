# ElasticTabstops (https://github.com/mariusv-github/ElasticTabstops), GPL v2 (LICENSE).
# Source revision 291a9fcee6fcdb1f0c79667138e5377e103f1476.
npp_add_plugin(ElasticTabstops DLLMAIN
	src/AboutDialog.cpp src/ElasticTabstops.cpp src/Hyperlinks.cpp
	RC src/resource.rc)
target_include_directories(ElasticTabstops PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src")
