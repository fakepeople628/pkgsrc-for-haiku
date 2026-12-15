$NetBSD: patch-lib_libv4lconvert_control_libv4lcontrol.c,v 1.1 2020/09/02 09:54:33 ryoon Exp $

--- lib/libv4lconvert/control/libv4lcontrol.c.orig	2020-05-02 12:16:20.000000000 +0000
+++ lib/libv4lconvert/control/libv4lcontrol.c
@@ -20,7 +20,7 @@
  */
 
 #include <sys/types.h>
-#ifndef __OpenBSD__
+#if !defined(__OpenBSD__) && !defined(__NetBSD__) && !defined(__HAIKU__)
 #include <sys/sysmacros.h>
 #endif
 #include <sys/mman.h>
@@ -38,7 +38,7 @@
 #include "libv4lcontrol.h"
 #include "libv4lcontrol-priv.h"
 #include "../libv4lsyscall-priv.h"
-#if defined(__OpenBSD__)
+#if defined(__OpenBSD__) || defined(__NetBSD__)
 #include <sys/videoio.h>
 #else
 #include <linux/videodev2.h>
@@ -360,6 +360,14 @@
 		unsigned short *vendor_id, unsigned short *product_id,
 		int *speed)
 {
+#if defined(__HAIKU__)
+	(void)data;
+	(void)sysfs_prefix;
+	(void)vendor_id;
+	(void)product_id;
+	(void)speed;
+	return 0;
+#else
 	FILE *f;
 	int i, minor_dev;
 	struct stat st;
@@ -456,6 +464,7 @@
 		return 0; /* Should never happen */
 
 	return 1;
+#endif
 }
 
 /*
@@ -591,9 +600,9 @@
 	data->dev_ops_priv = dev_ops_priv;
 
 	/* Check if the driver has indicated some form of flipping is needed */
-	if ((data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	if (((data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				  VIDIOC_G_INPUT, &input.index) == 0) &&
-	    (data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	    ((data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 	    			VIDIOC_ENUMINPUT, &input) == 0)) {
 		if (input.status & V4L2_IN_ST_HFLIP)
 			data->flags |= V4LCONTROL_HFLIPPED;
@@ -632,7 +641,7 @@
 		data->flags = strtoul(s, NULL, 0);
 
 	ctrl.id = V4L2_CTRL_FLAG_NEXT_CTRL;
-	if (data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	if ((data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_QUERYCTRL, &ctrl) == 0)
 		data->priv_flags |= V4LCONTROL_SUPPORTS_NEXT_CTRL;
 
@@ -641,7 +650,7 @@
 	if (always_needs_conversion || v4lcontrol_needs_conversion(data)) {
 		for (i = 0; i < V4LCONTROL_AUTO_ENABLE_COUNT; i++) {
 			ctrl.id = fake_controls[i].id;
-			rc = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+			rc = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 					VIDIOC_QUERYCTRL, &ctrl);
 			if (rc == -1 ||
 			    (rc == 0 &&
@@ -656,19 +665,19 @@
 	   different sensors with / without autogain or the necessary controls. */
 	while (data->flags & V4LCONTROL_WANTS_AUTOGAIN) {
 		ctrl.id = V4L2_CID_AUTOGAIN;
-		rc = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		rc = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_QUERYCTRL, &ctrl);
 		if (rc == 0 && !(ctrl.flags & V4L2_CTRL_FLAG_DISABLED))
 			break;
 
 		ctrl.id = V4L2_CID_EXPOSURE;
-		rc = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		rc = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_QUERYCTRL, &ctrl);
 		if (rc != 0 || (ctrl.flags & V4L2_CTRL_FLAG_DISABLED))
 			break;
 
 		ctrl.id = V4L2_CID_GAIN;
-		rc = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		rc = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_QUERYCTRL, &ctrl);
 		if (rc != 0 || (ctrl.flags & V4L2_CTRL_FLAG_DISABLED))
 			break;
@@ -686,7 +695,7 @@
 	if (data->controls == 0)
 		return data; /* No need to create a shared memory segment */
 
-	if (data->dev_ops->ioctl(data->dev_ops_priv, fd,
+	if ((data->dev_ops->ioctl)(data->dev_ops_priv, fd,
 			VIDIOC_QUERYCAP, &cap)) {
 		perror("libv4lcontrol: error querying device capabilities");
 		goto error;
@@ -880,7 +889,7 @@
 		}
 
 	/* find out what the kernel driver would respond. */
-	retval = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	retval = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_QUERYCTRL, arg);
 
 	if ((data->priv_flags & V4LCONTROL_SUPPORTS_NEXT_CTRL) &&
@@ -918,7 +927,7 @@
 			return 0;
 		}
 
-	return data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	return (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_G_CTRL, arg);
 }
 
@@ -980,7 +989,7 @@
 	int res;
 
 	v4lcontrol_alloc_valid_controls(data, ctrls, &dst);
-	res = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	res = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_G_EXT_CTRLS, &dst);
 	v4lcontrol_free_valid_controls(data, ctrls, &dst);
 	if (res)
@@ -1015,7 +1024,7 @@
 			return 0;
 		}
 
-	return data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	return (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_S_CTRL, arg);
 }
 
@@ -1051,7 +1060,7 @@
 		return res;
 
 	v4lcontrol_alloc_valid_controls(data, ctrls, &dst);
-	res = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	res = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_TRY_EXT_CTRLS, &dst);
 	v4lcontrol_free_valid_controls(data, ctrls, &dst);
 	return res;
@@ -1068,7 +1077,7 @@
 		return res;
 
 	v4lcontrol_alloc_valid_controls(data, ctrls, &dst);
-	res = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	res = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_S_EXT_CTRLS, &dst);
 	v4lcontrol_free_valid_controls(data, ctrls, &dst);
 	if (res)
