$NetBSD: patch-cmake_FindFlite.cmake,v 1.1 2022/11/28 13:44:14 nros Exp $

* pkgsrc flite does not use ALSA,
  the test will fail if pkgsrc alsa is
  installed and cmake finds it, this
  causes the flite feature to not be
  used in the package leading to PLIST
  breakage etc.

--- cmake/FindFlite.cmake.orig	2022-10-05 14:32:21.272294992 +0000
+++ cmake/FindFlite.cmake
@@ -28,12 +28,17 @@
 # Flite can be built with ALSA support,
 # in which case we need to link ALSA as well
 find_package(ALSA QUIET)
+set(ALSA_FOUND 0)
 
 cmake_push_check_state(RESET)
 
 set(CMAKE_REQUIRED_INCLUDES "${Flite_INCLUDE_DIR}")
 set(CMAKE_REQUIRED_LIBRARIES "${Flite_LIBRARY}")
 
+if(CMAKE_SYSTEM_NAME STREQUAL "Haiku")
+    list(APPEND CMAKE_REQUIRED_LIBRARIES network)
+endif()
+
 if(ALSA_FOUND)
     list(APPEND CMAKE_REQUIRED_LIBRARIES "${ALSA_LIBRARIES}")
 endif()
@@ -80,9 +85,14 @@
         INTERFACE_INCLUDE_DIRECTORIES "${Flite_INCLUDE_DIR}"
     )
     if(ALSA_FOUND)
-    set_target_properties(Flite::Flite PROPERTIES
-        INTERFACE_LINK_LIBRARIES "${ALSA_LIBRARIES}"
-    )
+        set_target_properties(Flite::Flite PROPERTIES
+            INTERFACE_LINK_LIBRARIES "${ALSA_LIBRARIES}"
+        )
+    endif()
+    if(CMAKE_SYSTEM_NAME STREQUAL "Haiku")
+        set_property(TARGET Flite::Flite APPEND PROPERTY
+            INTERFACE_LINK_LIBRARIES network
+        )
     endif()
 endif()
 
