--- source/shared_lib/sources/platform/posix/socket.cpp
+++ source/shared_lib/sources/platform/posix/socket.cpp
@@ -319,7 +319,7 @@
 //	class Socket
 // ===============================================
 
-#if defined(__FreeBSD__) || defined(__FreeBSD_kernel__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(BSD) || defined(__APPLE__) || defined(__linux__)
+#if defined(__FreeBSD__) || defined(__FreeBSD_kernel__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(BSD) || defined(__APPLE__) || defined(__linux__) || defined(__HAIKU__)
 # define USE_GETIFADDRS 1
 # include <ifaddrs.h>
 #endif
@@ -699,9 +699,40 @@
 		}
 	}
 
-#ifndef WIN32
-
-	// Now check all linux network devices
+#if defined(__HAIKU__)
+
+        // Haiku: enumerate IPv4 addresses using getifaddrs().
+        struct ifaddrs *ifap = NULL;
+        if (getifaddrs(&ifap) == 0) {
+                for (struct ifaddrs *p = ifap; p != NULL; p = p->ifa_next) {
+                        if (p->ifa_addr == NULL ||
+                                p->ifa_addr->sa_family != AF_INET) {
+                                continue;
+                        }
+
+                        if ((p->ifa_flags & IFF_UP) == 0) {
+                                continue;
+                        }
+
+                        char myhostaddr[101] = "";
+                        Ip::Inet_NtoA(
+                                SockAddrToUint32(p->ifa_addr),
+                                myhostaddr);
+
+                        if (strlen(myhostaddr) > 0 &&
+                                strncmp(myhostaddr, "127.", 4) != 0 &&
+                                strncmp(myhostaddr, "0.", 2) != 0) {
+                                if (std::find(ipList.begin(), ipList.end(),
+                                        myhostaddr) == ipList.end()) {
+                                        ipList.push_back(myhostaddr);
+                                }
+                        }
+                }
+                freeifaddrs(ifap);
+        }
+
+#elif !defined(WIN32)
+// Now check all linux network devices
 	//std::vector<string> intfTypes;
 	if(Socket::intfTypes.empty()) {
 		Socket::intfTypes.push_back("lo");
