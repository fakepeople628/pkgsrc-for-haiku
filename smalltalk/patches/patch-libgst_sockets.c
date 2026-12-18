--- libgst/sockets.c.orig	2026-12-18 05:43:26.913571840 +0000
+++ libgst/sockets.c	2026-12-18 05:43:41.730333184 +0000
@@ -183,7 +183,11 @@
 constantFunction (soReuseAddr, SO_REUSEADDR);
 constantFunction (sockStream, SOCK_STREAM);
 constantFunction (sockRaw, SOCK_RAW);
+#ifdef SOCK_RDM
 constantFunction (sockRDM, SOCK_RDM);
+#else
+constantFunction (sockRDM, -1);
+#endif
 constantFunction (sockDgram, SOCK_DGRAM);
 constantFunction (ipprotoIcmp, IPPROTO_ICMP);
 constantFunction (ipprotoUdp, IPPROTO_UDP);
