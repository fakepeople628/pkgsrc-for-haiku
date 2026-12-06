$NetBSD$

Add Haiku support for dirent without d_type and variable-length d_name.

--- src/filesystem.cpp.orig
+++ src/filesystem.cpp
@@ -193,7 +193,7 @@
 //--------------------------------------------------------------------------------------------------
 // Returns true if entry is a directory, false otherwise.
 //--------------------------------------------------------------------------------------------------
-#if defined(__MINGW32__)
+#if defined(__MINGW32__) || defined(__HAIKU__)
 bool is_directory( const dirent &/*entry*/, const std::string &full_path )
 {
     // no dirent::d_type
@@ -223,8 +223,8 @@
 // Returns true if the name of entry matches "." or "..".
 //--------------------------------------------------------------------------------------------------
 bool is_special_dir( const dirent &entry )
 {
-    return !strncmp( entry.d_name, ".",  sizeof( entry.d_name ) - 1 ) ||
-           !strncmp( entry.d_name, "..", sizeof( entry.d_name ) - 1 );
+    return strcmp( entry.d_name, "." ) == 0 ||
+           strcmp( entry.d_name, ".." ) == 0;
 }
