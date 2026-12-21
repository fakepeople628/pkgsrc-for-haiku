--- src/video/haiku/SDL_bvideo.cc.orig	2026-12-21 03:29:39.492044288 +0000
+++ src/video/haiku/SDL_bvideo.cc	2026-12-21 03:29:52.736886784 +0000
@@ -305,7 +305,7 @@
 extern "C" { int HAIKU_OpenURL(const char *url); }
 int HAIKU_OpenURL(const char *url)
 {
-    BUrl burl(url);
+    BUrl burl(url, true);
     const status_t rc = burl.OpenWithPreferredApplication(false);
     return (rc == B_NO_ERROR) ? 0 : SDL_SetError("URL open failed (err=%d)", (int)rc);
 }
