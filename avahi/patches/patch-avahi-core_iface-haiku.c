--- /dev/null	2026-12-10 11:21:14.032613000 +0000
+++ avahi-core/iface-haiku.c	2026-12-12 05:13:23.557318144 +0000
@@ -0,0 +1,186 @@
+/***
+  Avahi Haiku interface enumeration backend.
+***/
+
+#include <sys/types.h>
+#include <sys/socket.h>
+
+#include <ifaddrs.h>
+#include <net/if.h>
+#include <netinet/in.h>
+#include <netinet6/in6.h>
+
+#include <stdint.h>
+#include <string.h>
+
+#include "iface.h"
+#include <avahi-common/malloc.h>
+#include "log.h"
+
+static unsigned prefix_length(const void *netmask, size_t size) {
+    const uint8_t *p = netmask;
+    unsigned prefix = 0;
+    int zero_seen = 0;
+    size_t i;
+    unsigned j;
+
+    for (i = 0; i < size; i++) {
+        for (j = 0; j < 8; j++) {
+            int bit = (p[i] & (0x80 >> j)) != 0;
+
+            if (!bit)
+                zero_seen = 1;
+            else if (zero_seen)
+                return prefix;
+            else
+                prefix++;
+        }
+    }
+
+    return prefix;
+}
+
+static int address_is_global(const AvahiAddress *addr) {
+    if (addr->proto == AVAHI_PROTO_INET) {
+        uint32_t a = ntohl(addr->data.ipv4.address);
+
+        /* IPv4 link-local and loopback addresses are not global. */
+        if ((a & 0xffff0000U) == 0xa9fe0000U ||
+            (a & 0xff000000U) == 0x7f000000U)
+            return 0;
+
+        return 1;
+    }
+
+    if (addr->proto == AVAHI_PROTO_INET6) {
+        const uint8_t *a = addr->data.ipv6.address;
+
+        /* IPv6 link-local: fe80::/10 */
+        if (a[0] == 0xfe && (a[1] & 0xc0) == 0x80)
+            return 0;
+
+        /* IPv6 loopback: ::1 */
+        if (memcmp(a, "\0\0\0\0\0\0\0\0"
+                      "\0\0\0\0\0\0\0\1", 16) == 0)
+            return 0;
+
+        return 1;
+    }
+
+    return 0;
+}
+
+static void add_address(
+    AvahiInterfaceMonitor *m,
+    AvahiHwInterface *hw,
+    struct ifaddrs *ifa
+) {
+    AvahiAddress addr;
+    AvahiInterface *i;
+    AvahiInterfaceAddress *a;
+    unsigned prefix = 0;
+
+    memset(&addr, 0, sizeof(addr));
+
+    if (!ifa->ifa_addr || !ifa->ifa_netmask)
+        return;
+
+    if (ifa->ifa_addr->sa_family == AF_INET) {
+        const struct sockaddr_in *sin =
+            (const struct sockaddr_in *) ifa->ifa_addr;
+        const struct sockaddr_in *mask =
+            (const struct sockaddr_in *) ifa->ifa_netmask;
+
+        addr.proto = AVAHI_PROTO_INET;
+        memcpy(&addr.data.ipv4.address,
+               &sin->sin_addr, sizeof(sin->sin_addr));
+
+        prefix = prefix_length(&mask->sin_addr,
+                               sizeof(mask->sin_addr));
+
+    } else if (ifa->ifa_addr->sa_family == AF_INET6) {
+        const struct sockaddr_in6 *sin6 =
+            (const struct sockaddr_in6 *) ifa->ifa_addr;
+        const struct sockaddr_in6 *mask6 =
+            (const struct sockaddr_in6 *) ifa->ifa_netmask;
+
+        addr.proto = AVAHI_PROTO_INET6;
+        memcpy(addr.data.ipv6.address,
+               &sin6->sin6_addr, sizeof(sin6->sin6_addr));
+
+        prefix = prefix_length(&mask6->sin6_addr,
+                               sizeof(mask6->sin6_addr));
+    } else
+        return;
+
+    i = avahi_interface_monitor_get_interface(m, hw->index, addr.proto);
+    if (!i)
+        return;
+
+    if (avahi_interface_monitor_get_address(m, i, &addr))
+        return;
+
+    a = avahi_interface_address_new(m, i, &addr, prefix);
+    if (!a)
+        return;
+
+    a->global_scope = address_is_global(&addr);
+}
+
+int avahi_interface_monitor_init_osdep(AvahiInterfaceMonitor *m) {
+    struct ifaddrs *ifas, *ifa;
+
+    if (getifaddrs(&ifas) < 0)
+        return -1;
+
+    for (ifa = ifas; ifa; ifa = ifa->ifa_next) {
+        AvahiHwInterface *hw;
+        unsigned index;
+
+        if (!ifa->ifa_name || !ifa->ifa_addr)
+            continue;
+
+        index = if_nametoindex(ifa->ifa_name);
+        if (index == 0)
+            continue;
+
+        hw = avahi_interface_monitor_get_hw_interface(m, (AvahiIfIndex) index);
+
+        if (!hw) {
+            hw = avahi_hw_interface_new(m, (AvahiIfIndex) index);
+            if (!hw)
+                continue;
+
+            hw->name = avahi_strdup(ifa->ifa_name);
+            if (!hw->name)
+                continue;
+
+            hw->flags_ok =
+                (ifa->ifa_flags & IFF_UP) &&
+                ((ifa->ifa_flags & IFF_LOOPBACK) ||
+                 (ifa->ifa_flags & IFF_MULTICAST)) &&
+                (m->server->config.allow_point_to_point ||
+                 !(ifa->ifa_flags & IFF_POINTOPOINT));
+        }
+
+        add_address(m, hw, ifa);
+    }
+
+    freeifaddrs(ifas);
+
+    avahi_interface_monitor_sync(m);
+
+    return 0;
+}
+
+void avahi_interface_monitor_free_osdep(AvahiInterfaceMonitor *m) {
+}
+
+void avahi_interface_monitor_sync(AvahiInterfaceMonitor *m) {
+    m->list_complete = 1;
+
+    avahi_interface_monitor_check_relevant(m);
+    avahi_interface_monitor_update_rrs(m, 0);
+
+    avahi_log_info("Network interface enumeration completed.");
+}
\ No newline at end of file
