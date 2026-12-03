$NetBSD$

--- source/shared_lib/sources/platform/miniupnpc/minissdpc.c.orig
+++ source/shared_lib/sources/platform/miniupnpc/minissdpc.c
@@ -638,7 +638,7 @@
 					PRINT_SOCKET_ERROR("setsockopt");
 				}
 			} else {
-#ifdef HAS_IP_MREQN
+#if defined(HAS_IP_MREQN) && !defined(__HAIKU__)
 				/* was not an ip address, try with an interface name */
 				struct ip_mreqn reqn;	/* only defined with -D_BSD_SOURCE or -D_GNU_SOURCE */
 				memset(&reqn, 0, sizeof(struct ip_mreqn));
