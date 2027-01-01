--- src/plugins/platforms/haiku/qhaikuwindow.cpp.orig	2026-12-31 13:21:50.417071104 +0000
+++ src/plugins/platforms/haiku/qhaikuwindow.cpp	2026-12-31 13:26:23.048758784 +0000
@@ -84,6 +84,7 @@
     : QPlatformWindow(window)
     , m_window(nullptr)
     , m_windowState(Qt::WindowNoState)
+    , m_lastButtons(Qt::NoButton)
 {
     const QRect rect = initialGeometry(window, window->geometry(), DefaultWindowWidth, DefaultWindowHeight);
 
@@ -316,15 +317,65 @@
     QWindowSystemInterface::handleCloseEvent(window());
 }
 
-void QHaikuWindow::haikuMouseEvent(const QPoint &localPosition, const QPoint &globalPosition, Qt::MouseButtons buttons, Qt::KeyboardModifiers modifiers, Qt::MouseEventSource source)
-{
-    QWindowSystemInterface::handleMouseEvent(window(), localPosition, globalPosition,
-                                             buttons, modifiers, source);
-}
+void QHaikuWindow::haikuMouseEvent(
+    const QPoint &localPosition,
+    const QPoint &globalPosition,
+    Qt::MouseButtons buttons,
+    Qt::KeyboardModifiers modifiers,
+    Qt::MouseEventSource source)
+{
+    const int changedButtons = int(buttons) ^ int(m_lastButtons);
+
+    Qt::MouseButton button = Qt::NoButton;
+    QEvent::Type type = QEvent::MouseMove;
+
+    if (changedButtons != 0) {
+        const int changedButton = changedButtons & -changedButtons;
+
+        button = static_cast<Qt::MouseButton>(changedButton);
+
+        type = (int(buttons) & changedButton)
+            ? QEvent::MouseButtonPress
+            : QEvent::MouseButtonRelease;
+    }
 
-void QHaikuWindow::haikuWheelEvent(const QPoint &localPosition, const QPoint &globalPosition, int delta, Qt::Orientation orientation, Qt::KeyboardModifiers modifiers)
-{
-    QWindowSystemInterface::handleWheelEvent(window(), localPosition, globalPosition, delta, orientation, modifiers);
+    m_lastButtons = buttons;
+
+    QWindowSystemInterface::handleMouseEvent(
+        window(),
+        localPosition,
+        globalPosition,
+        buttons,
+        button,
+        type,
+        modifiers,
+        source
+    );
+}
+
+void QHaikuWindow::haikuWheelEvent(
+    const QPoint &localPosition,
+    const QPoint &globalPosition,
+    int delta,
+    Qt::Orientation orientation,
+    Qt::KeyboardModifiers modifiers)
+{
+    QPoint pixelDelta;
+    QPoint angleDelta;
+
+    if (orientation == Qt::Horizontal)
+        angleDelta.setX(delta);
+    else
+        angleDelta.setY(delta);
+
+    QWindowSystemInterface::handleWheelEvent(
+        window(),
+        localPosition,
+        globalPosition,
+        pixelDelta,
+        angleDelta,
+        modifiers
+    );
 }
 
 void QHaikuWindow::haikuKeyEvent(QEvent::Type type, int key, Qt::KeyboardModifiers modifiers, const QString &text)
