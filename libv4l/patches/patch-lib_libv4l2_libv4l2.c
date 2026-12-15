$NetBSD: patch-lib_libv4l2_libv4l2.c,v 1.2 2022/05/17 11:55:23 jperkin Exp $

Support SunOS.

--- lib/libv4l2/libv4l2.c.orig	2020-05-02 12:16:20.000000000 +0000
+++ lib/libv4l2/libv4l2.c +0000
@@ -133,7 +133,7 @@
 		devices[index].nreadbuffers;
 	req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
 	req.memory = V4L2_MEMORY_MMAP;
-	result = devices[index].dev_ops->ioctl(devices[index].dev_ops_priv,
+	result = (devices[index].dev_ops->ioctl)(devices[index].dev_ops_priv,
 			devices[index].fd, VIDIOC_REQBUFS, &req);
 	if (result < 0) {
 		int saved_err = errno;
@@ -163,7 +163,7 @@
 	req.count = 0;
 	req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
 	req.memory = V4L2_MEMORY_MMAP;
-	if (devices[index].dev_ops->ioctl(devices[index].dev_ops_priv,
+	if ((devices[index].dev_ops->ioctl)(devices[index].dev_ops_priv,
 			devices[index].fd, VIDIOC_REQBUFS, &req) < 0)
 		return;
 
@@ -186,7 +186,7 @@
 		buf.memory = V4L2_MEMORY_MMAP;
 		buf.index = i;
 		buf.reserved = buf.reserved2 = 0;
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				devices[index].fd, VIDIOC_QUERYBUF, &buf);
 		if (result) {
@@ -238,7 +238,7 @@
 	enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
 
 	if (!(devices[index].flags & V4L2_STREAMON)) {
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				devices[index].fd, VIDIOC_STREAMON, &type);
 		if (result) {
@@ -261,7 +261,7 @@
 	enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
 
 	if (devices[index].flags & V4L2_STREAMON) {
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				devices[index].fd, VIDIOC_STREAMOFF, &type);
 		if (result) {
@@ -292,7 +292,7 @@
 	buf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
 	buf.memory = V4L2_MEMORY_MMAP;
 	buf.index  = buffer_index;
-	result = devices[index].dev_ops->ioctl(devices[index].dev_ops_priv,
+	result = (devices[index].dev_ops->ioctl)(devices[index].dev_ops_priv,
 			devices[index].fd, VIDIOC_QBUF, &buf);
 	if (result) {
 		int saved_err = errno;
@@ -320,7 +320,7 @@
 	do {
 		frame_info_gen = devices[index].frame_info_generation;
 		pthread_mutex_unlock(&devices[index].stream_lock);
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				devices[index].fd, VIDIOC_DQBUF, buf);
 		pthread_mutex_lock(&devices[index].stream_lock);
@@ -575,7 +575,7 @@
 			buf.memory = V4L2_MEMORY_MMAP;
 			buf.index = i;
 			buf.reserved = buf.reserved2 = 0;
-			if (devices[index].dev_ops->ioctl(
+			if ((devices[index].dev_ops->ioctl)(
 					devices[index].dev_ops_priv,
 					devices[index].fd, VIDIOC_QUERYBUF,
 					&buf)) {
@@ -682,7 +682,7 @@
 	}
 
 	/* check that this is a v4l2 device */
-	if (dev_ops->ioctl(dev_ops_priv, fd, VIDIOC_QUERYCAP, &cap)) {
+	if ((dev_ops->ioctl)(dev_ops_priv, fd, VIDIOC_QUERYCAP, &cap)) {
 		int saved_err = errno;
 		V4L2_LOG_ERR("getting capabilities: %s\n", strerror(errno));
 		v4l2_plugin_cleanup(plugin_library, dev_ops_priv, dev_ops);
@@ -698,7 +698,7 @@
 
 	/* Get current cam format */
 	fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
-	if (dev_ops->ioctl(dev_ops_priv, fd, VIDIOC_G_FMT, &fmt)) {
+	if ((dev_ops->ioctl)(dev_ops_priv, fd, VIDIOC_G_FMT, &fmt)) {
 		int saved_err = errno;
 		V4L2_LOG_ERR("getting pixformat: %s\n", strerror(errno));
 		v4l2_plugin_cleanup(plugin_library, dev_ops_priv, dev_ops);
@@ -708,7 +708,7 @@
 
 	/* Check for frame rate setting support */
 	parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
-	if (dev_ops->ioctl(dev_ops_priv, fd, VIDIOC_G_PARM, &parm))
+	if ((dev_ops->ioctl)(dev_ops_priv, fd, VIDIOC_G_PARM, &parm))
 		parm.type = 0;
 
 	/* init libv4lconvert */
@@ -875,7 +875,15 @@
 	int index = v4l2_get_index(fd);
 
 	if (index == -1)
-		return syscall(SYS_dup, fd);
+#ifdef __sun
+		return syscall(SYS_fcntl, fd, F_DUPFD, 0);
+#else
+		#if defined(__HAIKU__)
+        return dup(fd);
+#else
+        return syscall(SYS_dup, fd);
+#endif
+#endif
 
 	devices[index].open_count++;
 
@@ -1013,7 +1021,7 @@
 		return result;
 
 	req_pix_fmt = src_fmt.fmt.pix;
-	result = devices[index].dev_ops->ioctl(devices[index].dev_ops_priv,
+	result = (devices[index].dev_ops->ioctl)(devices[index].dev_ops_priv,
 					       devices[index].fd,
 					       VIDIOC_S_FMT, &src_fmt);
 	if (result) {
@@ -1041,7 +1049,7 @@
 		struct v4l2_streamparm parm = {
 			.type = V4L2_BUF_TYPE_VIDEO_CAPTURE,
 		};
-		if (devices[index].dev_ops->ioctl(devices[index].dev_ops_priv,
+		if ((devices[index].dev_ops->ioctl)(devices[index].dev_ops_priv,
 						  devices[index].fd,
 						  VIDIOC_G_PARM, &parm))
 			return 0;
@@ -1143,7 +1151,9 @@
 		break;
 	case VIDIOC_S_STD:
 	case VIDIOC_S_INPUT:
+#ifdef VIDIOC_S_DV_TIMINGS
 	case VIDIOC_S_DV_TIMINGS:
+#endif
 		is_capture_request = 1;
 		stream_needs_locking = 1;
 		break;		
@@ -1151,7 +1161,7 @@
 
 	if (!is_capture_request) {
 no_capture_request:
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, request, arg);
 		saved_err = errno;
@@ -1209,7 +1219,7 @@
 	case VIDIOC_QUERYCAP: {
 		struct v4l2_capability *cap = arg;
 
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, VIDIOC_QUERYCAP, cap);
 		if (result == 0) {
@@ -1254,12 +1264,15 @@
 
 	case VIDIOC_S_STD:
 	case VIDIOC_S_INPUT:
-	case VIDIOC_S_DV_TIMINGS: {
+#ifdef VIDIOC_S_DV_TIMINGS
+	case VIDIOC_S_DV_TIMINGS:
+#endif
+	{
 		struct v4l2_format src_fmt = { 0 };
 		unsigned int orig_dest_pixelformat =
 			devices[index].dest_fmt.fmt.pix.pixelformat;
 
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, request, arg);
 		if (result)
@@ -1267,7 +1280,7 @@
 
 		/* These ioctls may have changed the device's fmt */
 		src_fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, VIDIOC_G_FMT, &src_fmt);
 		if (result) {
@@ -1318,7 +1331,7 @@
 		if (req->count > V4L2_MAX_NO_FRAMES)
 			req->count = V4L2_MAX_NO_FRAMES;
 
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, VIDIOC_REQBUFS, req);
 		if (result < 0)
@@ -1341,7 +1354,7 @@
 
 		/* Do a real query even when converting to let the driver fill in
 		   things like buf->field */
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, VIDIOC_QUERYBUF, buf);
 
@@ -1365,7 +1378,7 @@
 				break;
 		}
 
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, VIDIOC_QBUF, arg);
 
@@ -1384,7 +1397,7 @@
 
 		if (!v4l2_needs_conversion(index)) {
 			pthread_mutex_unlock(&devices[index].stream_lock);
-			result = devices[index].dev_ops->ioctl(
+			result = (devices[index].dev_ops->ioctl)(
 					devices[index].dev_ops_priv,
 					fd, VIDIOC_DQBUF, buf);
 			pthread_mutex_lock(&devices[index].stream_lock);
@@ -1441,7 +1454,7 @@
 			v4l2_adjust_src_fmt_to_fps(index, fps);
 		}
 
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 						devices[index].dev_ops_priv,
 						fd, VIDIOC_S_PARM, parm);
 		if (result)
@@ -1452,7 +1465,7 @@
 	}
 
 	default:
-		result = devices[index].dev_ops->ioctl(
+		result = (devices[index].dev_ops->ioctl)(
 				devices[index].dev_ops_priv,
 				fd, request, arg);
 		break;
@@ -1494,7 +1507,7 @@
 		return;
 
 	req_pix_fmt = src_fmt.fmt.pix;
-	if (devices[index].dev_ops->ioctl(devices[index].dev_ops_priv,
+	if ((devices[index].dev_ops->ioctl)(devices[index].dev_ops_priv,
 			devices[index].fd, VIDIOC_S_FMT, &src_fmt))
 		return;
 
@@ -1522,7 +1535,7 @@
 	src_fmt = orig_src_fmt;
 	dest_fmt = orig_dest_fmt;
 	req_pix_fmt = src_fmt.fmt.pix;
-	if (devices[index].dev_ops->ioctl(devices[index].dev_ops_priv,
+	if ((devices[index].dev_ops->ioctl)(devices[index].dev_ops_priv,
 			devices[index].fd, VIDIOC_S_FMT, &src_fmt)) {
 		V4L2_PERROR("restoring src fmt");
 		return;
