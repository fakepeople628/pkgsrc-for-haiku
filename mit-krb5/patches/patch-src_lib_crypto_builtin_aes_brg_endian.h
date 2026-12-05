--- lib/crypto/builtin/aes/brg_endian.h.orig
+++ lib/crypto/builtin/aes/brg_endian.h
@@ -41,7 +41,7 @@
 #elif defined( __linux__ ) || defined( __GNUC__ ) || defined( __GNU_LIBRARY__ )
 #  if !defined( __MINGW32__ ) && !defined( _AIX )
 #    include <endian.h>
-#    if !defined( __BEOS__ )
+#    if !defined( __BEOS__ ) && !defined( __HAIKU__ )
 #      include <byteswap.h>
 #    endif
 #  endif
