--- gmp/ltmain.sh.orig
+++ gmp/ltmain.sh
@@ -10658 +10658,8 @@
-	      func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+	      case $host_os in
+	        haiku*)
+	          func_show_eval "cp $obj $gentop/$newobj"
+	          ;;
+	        *)
+	          func_show_eval "ln $obj $gentop/$newobj || cp $obj $gentop/$newobj"
+	          ;;
+	      esac
