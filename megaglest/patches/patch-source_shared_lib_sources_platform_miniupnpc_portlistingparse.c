$NetBSD$

--- source/shared_lib/sources/platform/miniupnpc/portlistingparse.c.orig
+++ source/shared_lib/sources/platform/miniupnpc/portlistingparse.c
@@ -31,7 +31,7 @@
 
 /* Helper function */
 static UNSIGNED_INTEGER
-atoui(const char * p, int l)
+miniupnpc_atoui(const char * p, int l)
 {
 	UNSIGNED_INTEGER r = 0;
 	while(l > 0 && *p)
@@ -107,7 +107,7 @@
 		pm->remoteHost[l] = '\0';
 		break;
 	case NewExternalPort:
-		pm->externalPort = (unsigned short)atoui(data, l);
+		pm->externalPort = (unsigned short)miniupnpc_atoui(data, l);
 		break;
 	case NewProtocol:
 		if(l > 3)
@@ -116,21 +116,21 @@
 		pm->protocol[l] = '\0';
 		break;
 	case NewInternalPort:
-		pm->internalPort = (unsigned short)atoui(data, l);
+		pm->internalPort = (unsigned short)miniupnpc_atoui(data, l);
 		break;
 	case NewInternalClient:
 		memcpy(pm->internalClient, data, l);
 		pm->internalClient[l] = '\0';
 		break;
 	case NewEnabled:
-		pm->enabled = (unsigned char)atoui(data, l);
+		pm->enabled = (unsigned char)miniupnpc_atoui(data, l);
 		break;
 	case NewDescription:
 		memcpy(pm->description, data, l);
 		pm->description[l] = '\0';
 		break;
 	case NewLeaseTime:
-		pm->leaseTime = atoui(data, l);
+		pm->leaseTime = miniupnpc_atoui(data, l);
 		break;
 	default:
 		break;
