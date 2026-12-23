$NetBSD: patch-gio_gunixmounts.c,v 1.8 2024/10/22 09:50:38 adam Exp $

SunOS has sys/mntent.h but no mnt_opts.
XXX who else uses the sys/mntent.h case?
https://gitlab.gnome.org/GNOME/glib/merge_requests/890

--- gio/gunixmounts.c.orig	2024-10-17 11:08:41.000000000 +0000
+++ gio/gunixmounts.c
@@ -47,6 +47,10 @@
 #include <gstdio.h>
 #include <dirent.h>
 
+#ifdef __HAIKU__
+#include <fs_info.h>
+#endif
+
 #if defined(__ANDROID__) && (__ANDROID_API__ < 26)
 #include <mntent.h>
 /* the shared object of recent bionic libc's have hasmntopt symbol, but
@@ -806,7 +810,7 @@
                                              mntent.mnt_mountp,
                                              NULL,
                                              mntent.mnt_fstype,
-                                             mntent.mnt_opts,
+                                             mntent.mnt_mntopts,
                                              is_read_only);
 
       g_ptr_array_add (return_array, g_steal_pointer (&mount_entry));
@@ -1106,6 +1110,152 @@
   return NULL;
 }
 
+/* Haiku {{{2 */
+#elif defined(__HAIKU__)
+
+typedef struct
+{
+  char *path;
+  dev_t dev;
+  ino_t ino;
+} HaikuRootDir;
+
+static const char *
+get_mtab_monitor_file (void)
+{
+  return NULL;
+}
+
+static GUnixMountEntry **
+_g_unix_mounts_get_from_file (const char *table_path,
+                              uint64_t   *time_read_out,
+                              size_t     *n_entries_out)
+{
+  if (time_read_out != NULL)
+    *time_read_out = 0;
+
+  if (n_entries_out != NULL)
+    *n_entries_out = 0;
+
+  return NULL;
+}
+
+static GList *
+_g_get_unix_mounts (void)
+{
+  DIR *dirp;
+  struct dirent *d;
+  GList *root_dirs = NULL;
+  GList *return_list = NULL;
+  HaikuRootDir *root;
+  int32 pos = 0;
+  dev_t dev;
+
+  /*
+   * Collect directories directly below /.
+   * Haiku volumes are normally mounted at directories
+   * in the root filesystem.
+   */
+  dirp = opendir ("/");
+
+  if (dirp != NULL)
+    {
+      while ((d = readdir (dirp)) != NULL)
+        {
+          char *path;
+          struct stat statbuf;
+
+          if (strcmp (d->d_name, "..") == 0)
+            continue;
+
+          if (strcmp (d->d_name, ".") == 0)
+            path = g_strdup ("/");
+          else
+            path = g_build_filename ("/", d->d_name, NULL);
+
+          if (lstat (path, &statbuf) == 0 &&
+              S_ISDIR (statbuf.st_mode))
+            {
+              root = g_new (HaikuRootDir, 1);
+              root->path = path;
+              root->dev = statbuf.st_dev;
+              root->ino = statbuf.st_ino;
+
+              root_dirs = g_list_prepend (root_dirs, root);
+            }
+          else
+            {
+              g_free (path);
+            }
+        }
+
+      closedir (dirp);
+    }
+
+  /*
+   * Enumerate mounted filesystems using Haiku's native API.
+   */
+  while ((dev = next_dev (&pos)) >= 0)
+    {
+      fs_info info;
+      GList *l;
+
+      if (fs_stat_dev (dev, &info) < 0)
+        continue;
+
+      /*
+       * Match the filesystem root with the directory
+       * collected above.
+       */
+      for (l = root_dirs; l != NULL; l = l->next)
+        {
+          root = l->data;
+
+          if (root->dev == info.dev &&
+              root->ino == info.root)
+            break;
+        }
+
+      if (l != NULL)
+        {
+          const char *device_path;
+
+          device_path = info.device_name[0] != '\0'
+                      ? info.device_name
+                      : info.fsh_name;
+
+          GUnixMountEntry *mount_entry;
+
+          mount_entry = create_unix_mount_entry (
+              device_path,
+              root->path,
+              NULL,
+              info.fsh_name,
+              NULL,
+              (info.flags & B_FS_IS_READONLY) != 0);
+
+          return_list = g_list_prepend (
+              return_list, mount_entry);
+        }
+    }
+
+  /*
+   * Release temporary directory information.
+   */
+  while (root_dirs != NULL)
+    {
+      GList *link = root_dirs;
+      root = link->data;
+
+      g_free (root->path);
+      g_free (root);
+
+      root_dirs = g_list_delete_link (root_dirs, link);
+    }
+
+  return g_list_reverse (return_list);
+}
+
 /* Common code {{{2 */
 #else
 #error No _g_get_unix_mounts() implementation for system
@@ -1720,6 +1870,34 @@
   return NULL;
 }
 
+/* Haiku {{{2 */
+#elif defined(__HAIKU__)
+
+static GUnixMountPoint **
+_g_unix_mount_points_get_from_file (
+    const char *table_path,
+    uint64_t   *time_read_out,
+    size_t     *n_points_out)
+{
+  if (time_read_out != NULL)
+    *time_read_out = 0;
+
+  if (n_points_out != NULL)
+    *n_points_out = 0;
+
+  return NULL;
+}
+
+static GList *
+_g_get_unix_mount_points (void)
+{
+  /*
+   * Haiku does not use the standard Unix fstab interface
+   * for its dynamically mounted volumes.
+   */
+  return NULL;
+}
+
 /* Common code {{{2 */
 #else
 #error No g_get_mount_table() implementation for system
