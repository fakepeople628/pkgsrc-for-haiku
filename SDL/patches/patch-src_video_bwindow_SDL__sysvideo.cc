--- src/video/bwindow/SDL_sysvideo.cc.orig	2026-12-22 01:02:13.801112064 +0000
+++ src/video/bwindow/SDL_sysvideo.cc	2026-12-22 01:04:32.281542656 +0000
@@ -25,6 +25,8 @@
 
 #include <unistd.h>
 
+#include <stdint.h>
+
 #include "SDL_BWin.h"
 #include "SDL_timer.h"
 
@@ -650,7 +652,7 @@
 #else
 				if (get_image_symbol((image_id)cookie,"glBegin",B_SYMBOL_TYPE_ANY,&location) == B_OK) { // I don't know if that *did* work in BeOS
 #endif
-					_this->gl_config.dll_handle = (void*)info.id;
+					_this->gl_config.dll_handle = (void*)(intptr_t)info.id;
 					_this->gl_config.driver_loaded = 1;
 					SDL_strlcpy(_this->gl_config.driver_path, "libGL.so", SDL_arraysize(_this->gl_config.driver_path));
 				}
@@ -699,7 +701,7 @@
 	if (_this->gl_config.dll_handle != NULL) {
 		void *location = NULL;
 		status_t err;
-		if ((err = get_image_symbol((image_id)_this->gl_config.dll_handle, proc, B_SYMBOL_TYPE_ANY, &location)) == B_OK) {
+		if ((err = get_image_symbol((image_id)(intptr_t)_this->gl_config.dll_handle, proc, B_SYMBOL_TYPE_ANY, &location)) == B_OK) {
 			return location;
 		} else {
 			SDL_SetError("Couldn't find OpenGL symbol");
@@ -832,7 +834,7 @@
 
 #if SDL_VIDEO_OPENGL
 	if (_this->gl_config.dll_handle != NULL)
-		unload_add_on((image_id)_this->gl_config.dll_handle);
+		unload_add_on((image_id)(intptr_t)_this->gl_config.dll_handle);
 #endif
 
 	SDL_QuitBeApp();
