--- src/plugins/platforms/haiku/qhaikuapplication.cpp.orig	2026-12-31 12:46:51.007864320 +0000
+++ src/plugins/platforms/haiku/qhaikuapplication.cpp	2026-12-31 12:47:16.420478976 +0000
@@ -11,6 +11,8 @@
 #include <Entry.h>
 #include <Path.h>
 
+#include <QFile>
+
 QHaikuApplication::QHaikuApplication(const char *signature)
     : BApplication(signature)
 {
