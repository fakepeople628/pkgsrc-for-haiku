--- ltmain.sh.orig	2026-12-12 03:53:13.968884224 +0000
+++ ltmain.sh	2026-12-12 03:55:02.344195072 +0000
@@ -8184,7 +8184,14 @@
 		*) if test ! -f "$gentop/$newobj"; then break; fi ;;
 		esac
 	      done
-	      func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+	      case $host_os in
+	        haiku*)
+	          func_show_eval "cp $obj $gentop/$newobj"
+	          ;;
+	        *)
+	          func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+	          ;;
+	      esac
 	      oldobjs="$oldobjs $gentop/$newobj"
 	      ;;
 	    *) oldobjs="$oldobjs $obj" ;;
