# $NetBSD: Makefile,v 1.66 2026/12/15 11:48:01 wiz Exp $

.include "Makefile.common"

.if ${OPSYS} == "Haiku"
MESON_ARGS+=    -Dincludedir=include

MESON_ARGS+=    -Ddatadir=share
.endif

MESON_ARGS+=	-Denable-docs=false

.include "../../mk/bsd.pkg.mk"
