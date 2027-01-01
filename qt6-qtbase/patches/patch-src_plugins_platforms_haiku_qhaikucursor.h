--- src/plugins/platforms/haiku/qhaikucursor.h.orig	2026-12-31 13:10:02.129236992 +0000
+++ src/plugins/platforms/haiku/qhaikucursor.h	2026-12-31 13:10:23.111411200 +0000
@@ -8,6 +8,8 @@
 
 #include <Cursor.h>
 
+#include <QHash>
+
 QT_BEGIN_NAMESPACE
 
 class QHaikuCursor : public QPlatformCursor
