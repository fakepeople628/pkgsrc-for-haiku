$NetBSD$

--- src/service/testing/gnunet-cmds-helper.c.orig
+++ src/service/testing/gnunet-cmds-helper.c
@@ -298,1 +298,1 @@
-delay_shutdown_cb ()
+delay_shutdown_cb (void *cls)
