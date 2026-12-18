--- build-aux/libc-so-name.m4.orig	2026-12-18 05:51:06.301727744 +0000
+++ build-aux/libc-so-name.m4	2026-12-18 05:52:17.963903488 +0000
@@ -46,18 +46,25 @@
       *) gst_lib_path=$gst_lib_path/ ;;
     esac
   fi
-  case $gst_lib_path in
-    /*) gst_libc_search_path="${gst_lib_path}libc.so*
-	  ${gst_lib_path}libc-*.so
-	  ${gst_lib_path}libc.sl
-	  ${gst_lib_path}libSystem.dylib" ;;
-    *) gst_libc_search_path="/shlib/libc.so \
-	/lib/${gst_lib_path}libc.so* \
-	/usr/lib/${gst_lib_path}libc.so.* \
-	/usr/lib/${gst_lib_path}libc.sl \
-	/lib/${gst_lib_path}libc-*.so \
-	/System/Library/Frameworks/System.framework/System \
-	/usr/lib/libSystem.dylib"
+  case $host_os in
+    haiku*)
+      gst_libc_search_path="/boot/system/lib/libroot.so"
+      ;;
+    *)
+      case $gst_lib_path in
+        /*) gst_libc_search_path="${gst_lib_path}libc.so*
+              ${gst_lib_path}libc-*.so
+              ${gst_lib_path}libc.sl
+              ${gst_lib_path}libSystem.dylib" ;;
+        *) gst_libc_search_path="/shlib/libc.so \
+            /lib/${gst_lib_path}libc.so* \
+            /usr/lib/${gst_lib_path}libc.so.* \
+            /usr/lib/${gst_lib_path}libc.sl \
+            /lib/${gst_lib_path}libc-*.so \
+            /System/Library/Frameworks/System.framework/System \
+            /usr/lib/libSystem.dylib" ;;
+      esac
+      ;;
   esac
 
   gst_lib_sysroot=`$CC --print-sysroot`
