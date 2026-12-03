--- src/service/dht/plugin_dhtu_ip.c.orig
+++ src/service/dht/plugin_dhtu_ip.c
@@ -849,13 +849,13 @@
                            cmsg))
   {
     GNUNET_log (GNUNET_ERROR_TYPE_INFO,
-                "Got CMSG level %u (%d/%d), type %u (%d/%d)\n",
+                "Got CMSG level %u (%d/%d), type %u (IPv6 pktinfo %d)\n",
                 cmsg->cmsg_level,
                 (cmsg->cmsg_level == IPPROTO_IP),
                 (cmsg->cmsg_level == IPPROTO_IPV6),
                 cmsg->cmsg_type,
-                (cmsg->cmsg_type == IP_PKTINFO),
                 (cmsg->cmsg_type == IPV6_PKTINFO));
+#ifndef __HAIKU__
     if ( (cmsg->cmsg_level == IPPROTO_IP) &&
          (cmsg->cmsg_type == IP_PKTINFO) )
     {
@@ -886,6 +886,7 @@
       else
         GNUNET_break (0);
     }
+#endif
     if ( (cmsg->cmsg_level == IPPROTO_IPV6) &&
          (cmsg->cmsg_type == IPV6_PKTINFO) )
     {
@@ -1023,6 +1024,7 @@
   switch (af)
   {
   case AF_INET:
+#ifndef __HAIKU__
     {
       int on = 1;
 
@@ -1037,6 +1039,7 @@
                              "setsockopt");
       }
     }
+#endif
     {
       struct sockaddr_in sa = {
         .sin_family = AF_INET,
