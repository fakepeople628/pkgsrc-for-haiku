--- src/cairo-xlib-surface-shm.c.orig	2026-12-16 07:36:09.374865920 +0000
+++ src/cairo-xlib-surface-shm.c	2026-12-16 07:37:48.052690944 +0000
@@ -42,7 +42,7 @@
 #include "cairo-xlib-private.h"
 #include "cairo-xlib-surface-private.h"
 
-#if !HAVE_X11_EXTENSIONS_XSHM_H || !(HAVE_X11_EXTENSIONS_SHMPROTO_H || HAVE_X11_EXTENSIONS_SHMSTR_H)
+#if defined(__HAIKU__) ||  !HAVE_X11_EXTENSIONS_XSHM_H || !(HAVE_X11_EXTENSIONS_SHMPROTO_H || HAVE_X11_EXTENSIONS_SHMSTR_H)
 void _cairo_xlib_display_init_shm (cairo_xlib_display_t *display)
 {
     display->shm = NULL;
