--- packages/iconv/iconv.c.orig	2026-12-18 05:47:21.968097792 +0000
+++ packages/iconv/iconv.c	2026-12-18 05:47:31.245104640 +0000
@@ -66,7 +66,7 @@
 	      int readCount, OOP writeBufferOOP, int writeCount,
 	      OOP bytesLeftOOP)
 {
-  const char *inbuf;
+  char *inbuf;
   size_t inbytesleft;
   char *outbuf;
   size_t outbytesleft;
