--- src/detection/packages/packages_haiku.c.orig	2026-12-22 08:22:12.616562688 +0000
+++ src/detection/packages/packages_haiku.c	2026-12-22 08:23:17.874250240 +0000
@@ -9,4 +9,7 @@
         result->hpkgSystem = ffPackagesGetNumElements(FASTFETCH_TARGET_DIR_ROOT "/system/packages", false);
         result->hpkgUser = ffPackagesGetNumElements(FASTFETCH_TARGET_DIR_ROOT "/boot/home/config/packages", false);
     }
+    if (FF_PACKAGES_IS_ENABLED(options, PKGSRC)) {
+        result->pkgsrc = ffPackagesGetNumElements(FASTFETCH_TARGET_DIR_ROOT "/boot/home/pkg/pkgdb", true);
+    }
 }
