--- src/modules/rtp/rtp-native.c.orig	2026-12-12 10:25:30.780664832 +0000
+++ src/modules/rtp/rtp-native.c	2026-12-12 10:27:29.551550976 +0000
@@ -194,14 +194,18 @@
     size_t audio_length;
     size_t metadata_length;
     struct msghdr m;
+#ifdef SCM_TIMESTAMP
     struct cmsghdr *cm;
+#endif
     struct iovec iov;
     uint32_t header;
     uint32_t ssrc;
     uint8_t payload;
     unsigned cc;
     uint8_t aux[1024];
+#ifdef SCM_TIMESTAMP
     bool found_tstamp = false;
+#endif
 
     pa_assert(c);
     pa_assert(chunk);
@@ -362,6 +366,7 @@
         pa_memchunk_reset(&c->memchunk);
     }
 
+#ifdef SCM_TIMESTAMP
     for (cm = CMSG_FIRSTHDR(&m); cm; cm = CMSG_NXTHDR(&m, cm))
         if (cm->cmsg_level == SOL_SOCKET && cm->cmsg_type == SCM_TIMESTAMP) {
             memcpy(tstamp, CMSG_DATA(cm), sizeof(struct timeval));
@@ -373,6 +378,9 @@
         pa_log_warn("Couldn't find SCM_TIMESTAMP data in auxiliary recvmsg() data!");
         pa_zero(*tstamp);
     }
+#else
+    pa_zero(*tstamp);
+#endif
 
     return 0;
 
