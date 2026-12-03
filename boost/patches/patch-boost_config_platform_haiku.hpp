$NetBSD$

Haiku with GCC and libstdc++ supports C++11 type_traits and static_assert.

--- boost/config/platform/haiku.hpp.orig
+++ boost/config/platform/haiku.hpp
@@ -16,9 +16,7 @@
 #  define BOOST_HAS_THREADS
 #endif
 
-#define BOOST_NO_CXX11_HDR_TYPE_TRAITS
 #define BOOST_NO_CXX11_ATOMIC_SMART_PTR
-#define BOOST_NO_CXX11_STATIC_ASSERT
 #define BOOST_NO_CXX11_VARIADIC_MACROS
 
 //
