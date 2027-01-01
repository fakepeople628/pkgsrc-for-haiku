$NetBSD: patch-examples_loadables_finfo.c,v 1.2 2025/10/10 20:48:02 js Exp $

MAJOR_IN_MKDEV is not in config.h so will never be defined, for now just go
with the simple workaround for illumos which will definitely need mkdev.h.

--- examples/loadables/finfo.c.orig	2025-07-10 14:29:10.112908803 +0000
+++ examples/loadables/finfo.c
@@ -28,7 +28,7 @@
 #endif
 
 #include <sys/types.h>
-#ifdef MAJOR_IN_MKDEV
+#if defined(MAJOR_IN_MKDEV) || defined(__illumos__)
 #  include <sys/mkdev.h>
 #endif
 #ifdef MAJOR_IN_SYSMACROS
@@ -269,16 +269,18 @@
 	struct passwd	*pw;
 	struct group	*gr;
 	char	*owner;
+	#if !defined (__HAIKU__)
 	int	ma, mi, d;
 
 	ma = major (st->st_rdev);
 	mi = minor (st->st_rdev);
-#if defined (makedev)
+#if defined (makedev) && !defined(__QNX__)
 	d = makedev (ma, mi);
 #else
 	d = st->st_rdev & 0xFF;
 #endif
 	printf("Device (major/minor): %d (%d/%d)\n", d, ma, mi);
+	#endif /* !__HAIKU__ */
 
 	printf("Inode: %d\n", (int) st->st_ino);
 	printf("Mode: (%o) ", (int) st->st_mode);
