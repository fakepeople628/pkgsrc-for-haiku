$NetBSD: patch-src_libespeak-ng_voices.c,v 1.1 2025/05/11 12:31:23 ryoon Exp $

--- src/libespeak-ng/voices.c.orig	2024-12-12 13:28:01.000000000 +0000
+++ src/libespeak-ng/voices.c
@@ -98,7 +98,7 @@
 	}
 
 	len = strlen(buf);
-	while ((--len > 0) && isspace(buf[len]))
+	while ((--len > 0) && isspace((unsigned char)buf[len]))
 		buf[len] = 0;
 
 	if ((p = strstr(buf, "//")) != NULL)
@@ -188,7 +188,7 @@
 		switch (LookupMnem(keyword_tab, linebuf))
 		{
 		case V_NAME:
-			while (isspace(*p)) p++;
+			while (isspace((unsigned char)*p)) p++;
 			strncpy0(vname, p, sizeof(vname));
 			break;
 		case V_LANGUAGE:
@@ -383,7 +383,7 @@
 	// the meaning of the  numbers is bit ordinals, not integer values
 	// give an error if number > maxValue is read
 	while (*p != 0) {
-		while (isspace(*p)) p++;
+		while (isspace((unsigned char)*p)) p++;
 		int n;
 		if ((n = atoi(p)) > 0) {
 			p++;
@@ -480,6 +480,34 @@
 			language_type = voicename;
 	}
 
+        char *voice_language = strrchr(voicename, '/');
+
+        if (voice_language != NULL)
+            voice_language++;
+        else
+            voice_language = voicename;
+
+        /*
+         * Norwegian Bokmål voice name "nb" uses
+         * the shared Norwegian phoneme table "no".
+         */
+        if (strcmp(voice_language, "nb") == 0)
+            voice_language = "no";
+
+        if (strcmp(voice_language, "pap") == 0) {
+            /*
+             * Papamiento uses the Spanish phoneme table,
+             * but keeps its own dictionary and language identity.
+             */
+            if (SelectPhonemeTableName("es") >= 0) {
+                language_type = "pap";
+                strncpy0(phonemes_name, "es", sizeof(phonemes_name));
+            }
+        } else if (SelectPhonemeTableName(voice_language) >= 0) {
+            language_type = voice_language;
+            strncpy0(phonemes_name, voice_language, sizeof(phonemes_name));
+        }
+
 	if (!tone_only && (translator != NULL)) {
 		DeleteTranslator(translator);
 		translator = NULL;
@@ -508,7 +536,7 @@
 
 	while ((f_voice != NULL) && (fgets_strip(buf, sizeof(buf), f_voice) != NULL)) {
 		// isolate the attribute name
-		for (p = buf; (*p != 0) && !isspace(*p); p++) ;
+		for (p = buf; (*p != 0) && !isspace((unsigned char)*p); p++) ;
 		*p++ = 0;
 
 		if (buf[0] == 0) continue;
@@ -561,7 +589,7 @@
                 break;
             case V_NAME:
                 if (tone_only == 0) {
-                    while (isspace(*p)) p++;
+                    while (isspace((unsigned char)*p)) p++;
                     strncpy0(voice_name, p, sizeof(voice_name));
                 }
                 break;
