--- gio/gio-querymodules.c.orig	2026-12-13 01:29:36.341311488 +0000
+++ gio/gio-querymodules.c	2026-12-13 01:30:17.542113792 +0000
@@ -93,6 +93,11 @@
       module = g_module_open_full (path, G_MODULE_BIND_LAZY | G_MODULE_BIND_LOCAL, &error);
       g_free (path);
 
+#ifdef __HAIKU__
+      if (module)
+        g_module_make_resident (module);
+#endif
+
       if (module)
 	{
 	  gchar *modulename;
