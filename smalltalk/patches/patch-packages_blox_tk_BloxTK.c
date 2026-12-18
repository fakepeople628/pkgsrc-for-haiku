--- packages/blox/tk/BloxTK.c.orig	2026-12-18 05:46:13.973602816 +0000
+++ packages/blox/tk/BloxTK.c	2026-12-18 05:46:20.325582848 +0000
@@ -286,7 +286,7 @@
 static mst_Boolean xpmNextUI (XpmData * mdata, 
 			      unsigned int *ui_return);
 
-static mst_Boolean atoui (char *buf, 
+static mst_Boolean blox_atoui (char *buf, 
 			  int l, 
 			  unsigned int *ui_return);
 
@@ -456,7 +456,7 @@
  * returns true if one is found and false if not
  */
 mst_Boolean
-atoui (char *buf, int l, unsigned int *ui_return)
+blox_atoui (char *buf, int l, unsigned int *ui_return)
 {
   unsigned long int result;
 
@@ -475,7 +475,7 @@
   char buf[BUFSIZ + 1];
 
   l = xpmNextWord (mdata, buf, BUFSIZ);
-  return atoui (buf, l, ui_return);
+  return blox_atoui (buf, l, ui_return);
 }
 
 /*
@@ -601,7 +601,7 @@
 		       && xpmNextUI (data, &y_hotspot));
 	  else
 	    {
-	      hotspot = (atoui (buf, l, &x_hotspot)
+	      hotspot = (blox_atoui (buf, l, &x_hotspot)
 			 && xpmNextUI (data, &y_hotspot));
  	      l = xpmNextWord (data, buf, BUFSIZ);
 	    }
