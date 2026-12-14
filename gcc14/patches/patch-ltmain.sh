--- ltmain.sh.orig	2026-12-12 06:39:41.845152256 +0000
+++ ltmain.sh	2026-12-12 06:40:13.015728640 +0000
@@ -8162,7 +8162,7 @@
 		*) if test ! -f "$gentop/$newobj"; then break; fi ;;
 		esac
 	      done
-	      func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+	      func_show_eval "cp $obj $gentop/$newobj"
 	      oldobjs="$oldobjs $gentop/$newobj"
 	      ;;
 	    *) oldobjs="$oldobjs $obj" ;;
