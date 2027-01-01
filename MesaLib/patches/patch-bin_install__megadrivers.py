--- bin/install_megadrivers.py.orig	2027-01-01 00:49:24.216530944 +0000
+++ bin/install_megadrivers.py	2027-01-01 00:49:57.827588608 +0000
@@ -55,7 +55,10 @@
         if os.path.lexists(abs_driver):
             os.unlink(abs_driver)
         print('installing {} to {}'.format(args.megadriver, abs_driver))
-        os.link(master, abs_driver)
+        os.symlink(
+    os.path.relpath(master, os.path.dirname(abs_driver)),
+    abs_driver
+)
 
         try:
             ret = os.getcwd()
