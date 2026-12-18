--- packages/xml/expat/expat.c.orig	2026-12-18 05:48:30.117964800 +0000
+++ packages/xml/expat/expat.c	2026-12-18 05:49:08.661651456 +0000
@@ -478,14 +478,17 @@
 
 static void
 gst_SkippedEntityHandler (void *userData,
-			  const XML_Char * entityName)
+                          const XML_Char * entityName,
+                          int is_parameter_entity)
 {
+  (void) is_parameter_entity;
+
   XML_Parser p = userData;
   OOP parserOOP = XML_GetUserData (p);
   make_event (parserOOP,
-	      saxSkippedEntityClass,
-	      vmProxy->stringToOOP (entityName),
-	      NULL);
+              saxSkippedEntityClass,
+              vmProxy->stringToOOP (entityName),
+              NULL);
 
   XML_StopParser (p, 1);
 }
