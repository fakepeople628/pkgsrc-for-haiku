--- lib/rpc/pmap_rmt.c.orig
+++ lib/rpc/pmap_rmt.c
@@ -48,7 +48,7 @@
 #include <gssrpc/pmap_clnt.h>
 #include <gssrpc/pmap_rmt.h>
 #include <sys/socket.h>
-#ifdef sun
+#if defined(sun) || defined(__HAIKU__)
 #include <sys/sockio.h>
 #endif
 #ifdef OSF1
@@ -214,10 +214,10 @@
 				addrs[i++] = sa2sin(&ifreq.ifr_addr)->sin_addr;
 			}
 #else /* 4.2 BSD */
-			struct sockaddr_in *sockin;
+			const struct sockaddr_in *sockin;
 			sockin = sa2sin(&ifr->ifr_addr);
 			addrs[i++] = inet_makeaddr(inet_netof
-			  (sockin->sin_addr.s_addr), INADDR_ANY);
+			  (sockin->sin_addr), INADDR_ANY);
 #endif
 		}
 	}
