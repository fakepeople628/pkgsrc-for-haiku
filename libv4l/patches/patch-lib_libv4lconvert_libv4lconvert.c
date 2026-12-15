$NetBSD: patch-lib_libv4lconvert_libv4lconvert.c,v 1.1 2023/03/13 13:18:35 wiz Exp $

Symbol doesn't exist in NetBSD 10.99.2.

--- lib/libv4lconvert/libv4lconvert.c.orig	2023-02-24 16:49:19.000000000 +0000
+++ lib/libv4lconvert/libv4lconvert.c
@@ -133,7 +133,9 @@
 	{ V4L2_PIX_FMT_KONICA420,	12,	 6,	 3,	1 },
 	{ V4L2_PIX_FMT_SN9C20X_I420,	12,	 6,	 3,	1 },
 	{ V4L2_PIX_FMT_M420,		12,	 6,	 3,	1 },
+#ifdef V4L2_PIX_FMT_NV12_16L16
 	{ V4L2_PIX_FMT_NV12_16L16,	12,	 6,	 3,	1 },
+#endif
 	{ V4L2_PIX_FMT_NV12,		12,	 6,	 3,	1 },
 	{ V4L2_PIX_FMT_CPIA1,		 0,	 6,	 3,	1 },
 	/* JPEG and variants */
@@ -241,7 +243,7 @@
 
 		fmt.index = i;
 
-		if (data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		if ((data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_ENUM_FMT, &fmt))
 			break;
 
@@ -261,7 +263,7 @@
 	data->no_formats = i;
 
 	/* Check if this cam has any special flags */
-	if (data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	if ((data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_QUERYCAP, &cap) == 0) {
 		if (!strcmp((char *)cap.driver, "uvcvideo"))
 			data->flags |= V4LCONVERT_IS_UVC;
@@ -355,7 +357,7 @@
 	if (fmt->type != V4L2_BUF_TYPE_VIDEO_CAPTURE ||
 			(!v4lconvert_supported_dst_fmt_only(data) &&
 			 fmt->index < data->no_formats))
-		return data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		return (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_ENUM_FMT, fmt);
 
 	for (i = 0; i < ARRAY_SIZE(supported_dst_pixfmts); i++)
@@ -521,7 +523,7 @@
 
 		try_fmt = *dest_fmt;
 		try_fmt.fmt.pix.pixelformat = supported_src_pixfmts[i].fmt;
-		if (data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		if ((data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_TRY_FMT, &try_fmt))
 			continue;
 
@@ -596,7 +598,7 @@
 	if (!v4lconvert_supported_dst_format(dest_fmt->fmt.pix.pixelformat) ||
 			dest_fmt->type != V4L2_BUF_TYPE_VIDEO_CAPTURE ||
 			v4lconvert_do_try_format(data, &try_dest, &try_src)) {
-		result = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		result = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_TRY_FMT, dest_fmt);
 		if (src_fmt)
 			*src_fmt = *dest_fmt;
@@ -910,6 +912,7 @@
 		break;
 	}
 
+#ifdef V4L2_PIX_FMT_NV12_16L16
 		/* Conexant cx2341x raw video macroblock format */
 	case V4L2_PIX_FMT_NV12_16L16:
 		switch (dest_pix_fmt) {
@@ -927,6 +930,7 @@
 			break;
 		}
 		break;
+#endif
 
 		/* NV12 formats */
 	case V4L2_PIX_FMT_NV12:
@@ -1778,7 +1782,7 @@
 
 	for (i = 0; ; i++) {
 		frmsize.index = i;
-		if (data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		if ((data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_ENUM_FRAMESIZES, &frmsize))
 			break;
 
@@ -1837,7 +1841,7 @@
 			errno = EINVAL;
 			return -1;
 		}
-		return data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		return (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_ENUM_FRAMESIZES, frmsize);
 	}
 
@@ -1875,7 +1879,7 @@
 			errno = EINVAL;
 			return -1;
 		}
-		res = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+		res = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 				VIDIOC_ENUM_FRAMEINTERVALS, frmival);
 		if (res)
 			V4LCONVERT_ERR("%s\n", strerror(errno));
@@ -1921,7 +1925,7 @@
 	frmival->pixel_format = src_fmt.fmt.pix.pixelformat;
 	frmival->width = src_fmt.fmt.pix.width;
 	frmival->height = src_fmt.fmt.pix.height;
-	res = data->dev_ops->ioctl(data->dev_ops_priv, data->fd,
+	res = (data->dev_ops->ioctl)(data->dev_ops_priv, data->fd,
 			VIDIOC_ENUM_FRAMEINTERVALS, frmival);
 	if (res) {
 		int dest_pixfmt = dest_fmt.fmt.pix.pixelformat;
