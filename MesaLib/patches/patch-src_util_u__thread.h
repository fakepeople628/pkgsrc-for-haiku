$NetBSD: patch-src_util_u__thread.h,v 1.5 2022/03/13 15:50:05 tnn Exp $

Oracle Solaris has pthread_setname_np. illumos does not.
(actually, newer Illumos does have it, but never mind.)

Don't hard error when there's no pthread_setname_np.

handle NetBSD-style pthread_setaffinity_np(3)

--- src/util/u_thread.h.orig	2021-08-04 18:49:29.374474500 +0000
+++ src/util/u_thread.h
@@ -45,6 +45,7 @@
 
 #ifdef __HAIKU__
 #include <OS.h>
+#undef ALIGN
 #endif
 
 #if DETECT_OS_LINUX && !defined(ANDROID)
@@ -129,7 +130,7 @@
 static inline void u_thread_setname( const char *name )
 {
 #if defined(HAVE_PTHREAD)
-#if DETECT_OS_LINUX || DETECT_OS_CYGWIN || DETECT_OS_SOLARIS
+#if DETECT_OS_LINUX || DETECT_OS_CYGWIN
    int ret = pthread_setname_np(pthread_self(), name);
    if (ret == ERANGE) {
       char buf[16];
@@ -169,8 +170,32 @@
                          unsigned num_mask_bits)
 {
 #if defined(HAVE_PTHREAD_SETAFFINITY)
-   cpu_set_t cpuset;
+# if defined(__NetBSD__)
+   cpu_set_t *cpuset;
+   cpuset = cpuset_create();
+   if (cpuset == NULL)
+      return;
+   if (old_mask) {
+      if (pthread_getaffinity_np(thread, cpuset_size(cpuset), cpuset) != 0)
+         return false;
+
+      memset(old_mask, 0, num_mask_bits / 8);
+      for (unsigned i = 0; i < num_mask_bits && i < CPU_SETSIZE; i++) {
+         if (cpuset_isset(i, cpuset))
+            old_mask[i / 32] |= 1u << (i % 32);
+      }
+   }
 
+   cpuset_zero(cpuset);
+   for (unsigned i = 0; i < num_mask_bits && i < CPU_SETSIZE; i++) {
+      if (mask[i / 32] & (1u << (i % 32)))
+         cpuset_set(i, cpuset);
+   }
+   int err = pthread_setaffinity_np(thread, cpuset_size(cpuset), cpuset);
+   cpuset_destroy(cpuset);
+   return err == 0;
+# else
+   cpu_set_t cpuset;
    if (old_mask) {
       if (pthread_getaffinity_np(thread, sizeof(cpuset), &cpuset) != 0)
          return false;
@@ -188,7 +213,7 @@
          CPU_SET(i, &cpuset);
    }
    return pthread_setaffinity_np(thread, sizeof(cpuset), &cpuset) == 0;
-
+# endif
 #elif defined(_WIN32) && !defined(__CYGWIN__)
    DWORD_PTR m = mask[0];
 
@@ -242,7 +267,7 @@
 static inline int64_t
 util_thread_get_time_nano(thrd_t thread)
 {
-#if defined(HAVE_PTHREAD) && !defined(__APPLE__) && !defined(__HAIKU__)
+#if defined(HAVE_PTHREAD) && !defined(__APPLE__) && !defined(__HAIKU__) && !defined(__sun)
    struct timespec ts;
    clockid_t cid;
 
@@ -359,11 +384,13 @@
  * way), so thread_id's provide an alternative mechanism
  */
 
+#ifndef __HAIKU__
 #ifdef _WIN32
 typedef DWORD thread_id;
 #else
 typedef thrd_t thread_id;
 #endif
+#endif
 
 static inline thread_id
 util_get_thread_id(void)
@@ -377,6 +404,8 @@
     */
 #ifdef _WIN32
    return GetCurrentThreadId();
+#elif defined(__HAIKU__)
+   return find_thread(NULL);
 #else
    return thrd_current();
 #endif
@@ -386,7 +415,7 @@
 static inline int
 util_thread_id_equal(thread_id t1, thread_id t2)
 {
-#ifdef _WIN32
+#if defined(_WIN32) || defined(__HAIKU__)
    return t1 == t2;
 #else
    return thrd_equal(t1, t2);
