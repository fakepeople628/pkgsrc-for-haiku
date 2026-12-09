--- ltmain.sh.orig
+++ ltmain.sh
@@ -8184,7 +8184,14 @@
 		*) if test ! -f "$gentop/$newobj"; then break; fi ;;
 		esac
 	      done
-	      func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+	      case $host_os in
+		      haiku*)
+			func_show_eval "cp $obj $gentop/$newobj"
+			;;
+		      *)
+			func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+			;;
+		      esac
 	      oldobjs="$oldobjs $gentop/$newobj"
 	      ;;
 	    *) oldobjs="$oldobjs $obj" ;;
