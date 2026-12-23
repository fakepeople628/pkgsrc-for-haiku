--- gio/gipv6tclassmessage.c.orig	2026-12-13 01:51:51.427819008 +0000
+++ gio/gipv6tclassmessage.c	2026-12-13 01:52:55.370933760 +0000
@@ -70,7 +70,12 @@
 static int
 g_ipv6_tclass_message_get_msg_type (GSocketControlMessage *message)
 {
+#ifdef IPV6_TCLASS
   return IPV6_TCLASS;
+#else
+  /* IPv6 traffic class ancillary messages are not supported. */
+  return -1;
+#endif
 }
 
 static void
@@ -82,6 +87,10 @@
 static GSocketControlMessage *
 g_ipv6_tclass_message_deserialize (gint level, gint type, gsize size, gpointer data)
 {
+#ifndef IPV6_TCLASS
+  /* IPv6 traffic class ancillary messages are not supported. */
+  return NULL;
+#else
   GIPv6TclassMessage *message;
 
   if (level != IPPROTO_IPV6 || type != IPV6_TCLASS)
@@ -94,6 +103,7 @@
   message->tclass = *(int *) data;
 
   return G_SOCKET_CONTROL_MESSAGE (message);
+#endif
 }
 
 static void
