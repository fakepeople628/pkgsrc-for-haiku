--- src/cairo-xlib-surface.c.orig	2026-12-16 07:31:48.761004032 +0000
+++ src/cairo-xlib-surface.c	2026-12-16 07:34:42.203161600 +0000
@@ -77,9 +77,11 @@
 
 #include <X11/Xutil.h> /* for XDestroyImage */
 
+#if !defined(__HAIKU__)
 #include <X11/extensions/XShm.h>
 #include <sys/ipc.h>
 #include <sys/shm.h>
+#endif
 
 #define DEBUG 0
 
@@ -783,6 +785,7 @@
         return _cairo_surface_create_in_error (status);
 
     pixman_format = _pixman_format_for_xlib_surface (surface);
+    #if !defined(__HAIKU__)
     if (try_shm && pixman_format) {
 	image = (cairo_image_surface_t *)
 	    _cairo_xlib_surface_create_shm__image (surface, pixman_format,
@@ -812,6 +815,7 @@
 	    image = NULL;
 	}
     }
+    #endif
 
     if (surface->use_pixmap == 0) {
 	cairo_xlib_error_func_t old_handler;
@@ -1349,10 +1353,12 @@
     if (unlikely (status))
 	goto BAIL;
 
+    #if !defined(__HAIKU__)
     if (ximage.obdata)
 	XShmPutImage (display->display, surface->drawable, gc, &ximage,
 		      src_x, src_y, dst_x, dst_y, width, height, True);
     else
+    #endif
 	XPutImage (display->display, surface->drawable, gc, &ximage,
 		   src_x, src_y, dst_x, dst_y, width, height);
 
