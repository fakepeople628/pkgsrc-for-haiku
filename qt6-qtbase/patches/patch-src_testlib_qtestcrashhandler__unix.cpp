--- src/testlib/qtestcrashhandler_unix.cpp.orig	2026-12-31 00:05:08.294912000 +0000
+++ src/testlib/qtestcrashhandler_unix.cpp	2026-12-31 00:06:39.926154752 +0000
@@ -39,6 +39,8 @@
 #  include <sys/ucontext.h>
 # elif __has_include(<ucontext.h>)
 #  include <ucontext.h>
+# elif defined(Q_OS_HAIKU)
+// Haiku defines ucontext_t in <signal.h>.
 # else
 using ucontext_t = void;
 # endif
