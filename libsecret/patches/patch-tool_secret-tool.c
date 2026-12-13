--- tool/secret-tool.c.orig	2026-12-12 12:48:13.033292288 +0000
+++ tool/secret-tool.c	2026-12-12 13:00:59.216530944 +0000
@@ -29,6 +29,12 @@
 #include <stdlib.h>
 #include <string.h>
 
+#ifdef __HAIKU__
+#include <stdio.h>
+#include <termios.h>
+#include <unistd.h>
+#endif
+
 #define SECRET_ALIAS_PREFIX "/org/freedesktop/secrets/aliases/"
 #define SECRET_COLLECTION_PREFIX "/org/freedesktop/secrets/collection/"
 
@@ -277,14 +283,55 @@
 	                              (GDestroyNotify)secret_password_free);
 }
 
+#ifdef __HAIKU__
+static gchar *
+haiku_getpass (const gchar *prompt)
+{
+        static gchar password[8192];
+        struct termios old_termios;
+        struct termios new_termios;
+        gboolean echo_disabled = FALSE;
+
+        if (tcgetattr (STDIN_FILENO, &old_termios) == 0) {
+                new_termios = old_termios;
+                new_termios.c_lflag &= ~ECHO;
+
+                if (tcsetattr (STDIN_FILENO, TCSAFLUSH,
+                               &new_termios) == 0)
+                        echo_disabled = TRUE;
+        }
+
+        fputs (prompt, stdout);
+        fflush (stdout);
+
+        if (fgets (password, sizeof (password), stdin) == NULL) {
+                password[0] = '\0';
+        } else {
+                password[strcspn (password, "\r\n")] = '\0';
+        }
+
+        if (echo_disabled) {
+                tcsetattr (STDIN_FILENO, TCSAFLUSH, &old_termios);
+                putchar ('\n');
+        }
+
+        return password;
+}
+#endif
+
 static SecretValue *
 read_password_tty (void)
 {
-	gchar *password;
+        gchar *password;
+
+#ifdef __HAIKU__
+        password = haiku_getpass ("Password: ");
+#else
+        password = getpass ("Password: ");
+#endif
 
-	password = getpass ("Password: ");
-	return secret_value_new_full (password, -1, "text/plain",
-	                              (GDestroyNotify)secret_password_wipe);
+        return secret_value_new_full (password, -1, "text/plain",
+                                      (GDestroyNotify)secret_password_wipe);
 }
 
 static int
