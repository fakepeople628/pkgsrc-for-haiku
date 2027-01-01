--- examples/loadables/getconf.c.orig	2027-01-01 04:37:31.487587840 +0000
+++ examples/loadables/getconf.c	2027-01-01 04:37:50.022544384 +0000
@@ -286,7 +286,9 @@
 #else
     { "_POSIX_ARG_MAX", _POSIX_ARG_MAX, CONSTANT },
 #endif
+#ifdef _SC_ASYNCHRONOUS_IO
     { "_POSIX_ASYNCHRONOUS_IO", _SC_ASYNCHRONOUS_IO, SYSCONF },
+#endif
 #ifdef _SC_CHILD_MAX
     { "_POSIX_CHILD_MAX", _SC_CHILD_MAX, SYSCONF },
 #else
@@ -838,8 +840,12 @@
     { "POSIX2_PBS_MESSAGE", _SC_2_PBS_MESSAGE, SYSCONF },
     { "SYMLOOP_MAX", _SC_SYMLOOP_MAX, SYSCONF },
     { "STREAM_MAX", _SC_STREAM_MAX, SYSCONF },
+#ifdef _SC_AIO_LISTIO_MAX
     { "AIO_LISTIO_MAX", _SC_AIO_LISTIO_MAX, SYSCONF },
+#endif
+#ifdef _SC_AIO_MAX
     { "AIO_MAX", _SC_AIO_MAX, SYSCONF },
+#endif
 #ifdef _SC_AIO_PRIO_DELTA_MAX
     { "AIO_PRIO_DELTA_MAX", _SC_AIO_PRIO_DELTA_MAX, SYSCONF },
 #endif
