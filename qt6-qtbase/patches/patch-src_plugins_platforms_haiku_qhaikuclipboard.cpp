--- src/plugins/platforms/haiku/qhaikuclipboard.cpp.orig	2026-12-31 12:55:36.309067776 +0000
+++ src/plugins/platforms/haiku/qhaikuclipboard.cpp	2026-12-31 13:07:31.001310720 +0000
@@ -53,7 +53,7 @@
 
         for (int i = 0; clipboard->GetInfo(B_MIME_TYPE, i, &name, &type, &count) == B_OK; i++) {
             const void *data = nullptr;
-            int32 dataLen = 0;
+           ssize_t dataLen = 0;
 
             const status_t status = clipboard->FindData(name, B_MIME_TYPE, &data, &dataLen);
             if (dataLen && (status == B_OK)) {
@@ -95,9 +95,9 @@
         BMessage *clipboard = be_clipboard->Data();
         if (clipboard) {
             const QStringList formats = mimeData->formats();
-            Q_FOREACH (const QString &format, formats) {
+            for (const QString &format : formats) {
                 const QByteArray data = mimeData->data(format).data();
-                clipboard->AddData(format.toUtf8(), B_MIME_TYPE, data, data.count());
+                clipboard->AddData(format.toUtf8(), B_MIME_TYPE, data, data.size());
             }
         }
     }
