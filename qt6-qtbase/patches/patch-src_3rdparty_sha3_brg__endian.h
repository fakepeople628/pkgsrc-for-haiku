--- src/3rdparty/sha3/brg_endian.h.orig	2026-12-30 10:06:37.011796480 +0000
+++ src/3rdparty/sha3/brg_endian.h	2026-12-30 10:07:16.757596160 +0000
@@ -42,7 +42,7 @@
 #elif defined( __linux__ ) || defined( __GNUC__ ) || defined( __GNU_LIBRARY__ )
 #  if !defined( __MINGW32__ ) && !defined( _AIX ) && !defined(Q_OS_QNX)
 #    include <endian.h>
-#    if !defined( __BEOS__ ) && !defined(Q_OS_RTEMS) && !defined(Q_OS_VXWORKS)
+#    if !defined( __BEOS__ ) && !defined(__HAIKU__) && !defined(Q_OS_RTEMS) && !defined(Q_OS_VXWORKS)
 #      include <byteswap.h>
 #    endif
 #  endif
