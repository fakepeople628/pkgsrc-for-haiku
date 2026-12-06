$NetBSD$

Fix typo in optional::swap(): full is a data member.

--- src/optional.h.orig
+++ src/optional.h
@@ -212,3 +212,3 @@
             if( full && other.full ) {
                 swap( get(), other.get() );
-            } else if( other.full() ) {
+            } else if( other.full ) {
