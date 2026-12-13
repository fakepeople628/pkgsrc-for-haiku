--- tls/gnutls/gnutls-module.c.orig	2026-10-23 18:58:04.000000000 +0000
+++ tls/gnutls/gnutls-module.c	2026-12-13 01:08:16.901513216 +0000
@@ -27,6 +27,27 @@
 #include <gio/gio.h>
 #include <glib/gi18n-lib.h>
 
+#ifdef __HAIKU__
+#include <gmodule.h>
+
+static GModule *gnutls_module;
+
+static void
+keep_gnutls_resident (void)
+{
+  if (gnutls_module == NULL)
+    {
+      gnutls_module = g_module_open ("libgnutls.so.30",
+                                     G_MODULE_BIND_LAZY);
+      if (gnutls_module != NULL)
+        g_module_make_resident (gnutls_module);
+      else
+        g_warning ("Failed to keep GnuTLS resident: %s",
+                   g_module_error ());
+    }
+}
+#endif
+
 #include "gtlsbackend-gnutls.h"
 #include "visibility.h"
 
@@ -39,6 +60,10 @@
   gchar *base_dir;
 #endif
 
+#ifdef __HAIKU__
+  keep_gnutls_resident ();
+#endif
+
   g_tls_backend_gnutls_register (module);
 
 #ifdef G_OS_WIN32
@@ -66,5 +91,10 @@
     G_TLS_BACKEND_EXTENSION_POINT_NAME,
     NULL
   };
+
+#ifdef __HAIKU__
+  keep_gnutls_resident ();
+#endif
+
   return g_strdupv (eps);
 }
