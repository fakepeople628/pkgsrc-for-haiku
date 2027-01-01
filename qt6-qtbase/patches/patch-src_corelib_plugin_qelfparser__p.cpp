$NetBSD: patch-src_corelib_plugin_qelfparser__p.cpp,v 1.4 2025/09/13 14:31:53 tsutsui Exp $

- fix incorrect alignment calculation in Qt ELF note parser,
  which can fail on NetBSD/earmv7hf due to a .note.netbsd.march
  section containing 9 byte n_descsz (e.g. "earmv7hf") (PR/59096)

--- src/corelib/plugin/qelfparser_p.cpp.orig	2025-09-12 13:29:40.513080754 +0000
+++ src/corelib/plugin/qelfparser_p.cpp
@@ -21,6 +21,62 @@
 #  error "Need ELF header to parse plugins."
 #endif
 
+/*
+ * Haiku's ELF headers do not define all the standard ELF constants
+ * used by Qt's ELF plugin parser.
+ */
+#ifndef EI_OSABI
+#  define EI_OSABI       7
+#endif
+#ifndef EI_ABIVERSION
+#  define EI_ABIVERSION  8
+#endif
+
+#ifndef ELFOSABI_SYSV
+#  define ELFOSABI_SYSV     0
+#endif
+#ifndef ELFOSABI_HPUX
+#  define ELFOSABI_HPUX     1
+#endif
+#ifndef ELFOSABI_NETBSD
+#  define ELFOSABI_NETBSD   2
+#endif
+#ifndef ELFOSABI_LINUX
+#  define ELFOSABI_LINUX    3
+#endif
+#ifndef ELFOSABI_SOLARIS
+#  define ELFOSABI_SOLARIS  6
+#endif
+#ifndef ELFOSABI_AIX
+#  define ELFOSABI_AIX      7
+#endif
+#ifndef ELFOSABI_IRIX
+#  define ELFOSABI_IRIX     8
+#endif
+#ifndef ELFOSABI_FREEBSD
+#  define ELFOSABI_FREEBSD  9
+#endif
+#ifndef ELFOSABI_OPENBSD
+#  define ELFOSABI_OPENBSD  12
+#endif
+
+#ifndef SHF_STRINGS
+#  define SHF_STRINGS  0x20
+#endif
+#ifndef SHF_TLS
+#  define SHF_TLS      0x400
+#endif
+
+#ifndef PF_X
+#  define PF_X  0x1
+#endif
+#ifndef PF_W
+#  define PF_W  0x2
+#endif
+#ifndef PF_R
+#  define PF_R  0x4
+#endif
+
 QT_BEGIN_NAMESPACE
 
 using namespace Qt::StringLiterals;
@@ -620,12 +676,12 @@
             // overflow check: calculate where the next note will be, if it exists
             T::Off next_offset = offset;
             next_offset += sizeof(T::Nhdr);          // can't overflow (we checked above)
-            next_offset += NoteAlignment - 3;        // offset is aligned, this can't overflow
+            next_offset += NoteAlignment - 1;        // offset is aligned, this can't overflow
             if (qAddOverflow<T::Off>(next_offset, n_namesz, &next_offset))
                 break;
             next_offset &= -NoteAlignment;
 
-            next_offset += NoteAlignment - 3;        // offset is aligned, this can't overflow
+            next_offset += NoteAlignment - 1;        // offset is aligned, this can't overflow
             if (qAddOverflow<T::Off>(next_offset, n_descsz, &next_offset))
                 break;
             next_offset &= -NoteAlignment;
