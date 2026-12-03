$NetBSD$

--- src/include/gnunet_testing_plugin.h.orig
+++ src/include/gnunet_testing_plugin.h
@@ -56,1 +56,1 @@
-(*GNUNET_TESTING_cmd_helper_finish_cb) ();
+(*GNUNET_TESTING_cmd_helper_finish_cb) (enum GNUNET_GenericReturnValue rv);
