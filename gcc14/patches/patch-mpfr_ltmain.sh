--- mpfr/ltmain.sh.orig	2026-12-12 06:41:23.439353344 +0000
+++ mpfr/ltmain.sh	2026-12-12 06:41:48.730857472 +0000
@@ -10942,7 +10942,7 @@
 		*) if test ! -f "$gentop/$newobj"; then break; fi ;;
 		esac
 	      done
-	      func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+	      func_show_eval "cp $obj $gentop/$newobj"
 	      func_append oldobjs " $gentop/$newobj"
 	      ;;
 	    *) func_append oldobjs " $obj" ;;
