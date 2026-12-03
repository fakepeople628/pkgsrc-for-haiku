--- src/cli/reclaim/gnunet-did.c.orig
+++ src/cli/reclaim/gnunet-did.c
@@ -309,7 +309,9 @@
 
 // Needed because create_did_ego_lookup_cb() and
 // create_did_ego_create_cb() can call each other
-static void create_did_ego_lockup_cb ();
+static void
+create_did_ego_lockup_cb (void *cls,
+                          struct GNUNET_IDENTITY_Ego *ego);
 
 /**
  * @brief Create a DID(-Document). Called after DID has been created
