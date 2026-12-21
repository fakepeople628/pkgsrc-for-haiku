--- src/misc/haiku/SDL_sysurl.cc.orig	2026-12-21 03:30:55.878706688 +0000
+++ src/misc/haiku/SDL_sysurl.cc	2026-12-21 03:31:08.775159808 +0000
@@ -24,7 +24,7 @@
 
 int SDL_SYS_OpenURL(const char *url)
 {
-    BUrl burl(url);
+    BUrl burl(url, true);
     const status_t rc = burl.OpenWithPreferredApplication(false);
     return (rc == B_NO_ERROR) ? 0 : SDL_SetError("URL open failed (err=%d)", (int) rc);
 }
