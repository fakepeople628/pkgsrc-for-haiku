--- src/network/socket/qnativesocketengine_unix.cpp.orig	2026-12-30 10:54:53.115343360 +0000
+++ src/network/socket/qnativesocketengine_unix.cpp	2026-12-30 10:56:20.851181568 +0000
@@ -171,10 +171,11 @@
         }
         break;
     case QNativeSocketEngine::KeepAliveIdleOption:
+#if defined(TCP_KEEPALIVE)
         level = IPPROTO_TCP;
-#ifdef TCP_KEEPALIVE
         n = TCP_KEEPALIVE;
-#else
+#elif defined(TCP_KEEPIDLE)
+        level = IPPROTO_TCP;
         n = TCP_KEEPIDLE;
 #endif
         break;
