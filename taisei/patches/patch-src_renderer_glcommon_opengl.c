$NetBSD$

--- src/renderer/glcommon/opengl.c.orig
+++ src/renderer/glcommon/opengl.c
@@ -267,8 +267,10 @@
 	EXT_FLAG(internalformat_query2);
 
 #ifndef STATIC_GLES3
-	CHECK_CORE(GL_ATLEAST(4, 3));
-	CHECK_EXT(GL_ARB_internalformat_query2);
+	if(HAVE_GL_FUNC(glGetInternalformati64v)) {
+		CHECK_CORE(GL_ATLEAST(4, 3));
+		CHECK_EXT(GL_ARB_internalformat_query2);
+	}
 #endif
 
 	EXT_MISSING();
