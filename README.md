Below is a list of packages that I have successfully built and installed on Haiku from pkgsrc at the moment.
Please note that this list is currently under construction and is not complete.

### Status Legend

- ◎ = Packages that have been confirmed to build successfully without patches
- ○ = Package has uploaded the necessary patches for a successful build
- △ = Packages that have not yet uploaded the necessary patches for a successful build
- □ = Package that requires editing to change include written in the PLIST file to develop/headers due to Haiku-specific Meson behavior

### Package List

- CUnit-2.1.3nb1     
- ImageMagick-7.1.2.21nb9 
- LuaJIT2-2.1.1713773202nb1 
- MesaLib-21.3.9nb5   
- SDL-1.2.15nb51     
- SDL2-2.32.10nb6     
- SDL2_gfx-1.0.4nb16  
- SDL2_image-2.6.3nb11 
- SDL2_mixer-2.8.2nb4 
- SDL2_ttf-2.24.0nb4  
- SDL_image-1.2.12nb16 
- SDL_mixer-1.2.12nb9 
- SDL_sound-1.0.3nb9  
- SDL_ttf-2.0.11nb7   
- alsa-lib-1.2.16.1  
- ardour-8.10.0nb19   
- asc-2.6.1.0nb44     
- asciidoc-10.2.1nb6  
- assimp-6.0.5        
- at-spi2-core-2.62.1 
- atkmm-2.28.5nb3     □
- aubio-0.4.9nb21     
- autoconf-2.73       
- automake-1.19       
- bash-5.3.20         
- bison-3.8.2nb1      ◎
- bitcoin-31.1nb7     △
- blas-3.12.1         
- bmake-20240909      ◎
- boost-headers-1.92.0 
- boost-jam-1.92.0    
- boost-libs-1.92.0   
- bootstrap-extra-files-20250308 
- bootstrap-mk-files-20250601 
- brotli-1.2.1        
- bsdtar-3.8.11       
- bzip2-1.0.8         
- cairo-1.18.6nb2     △□
- cairomm-1.14.6nb3   □
- capnproto-1.5.0    
- cataclysm-dda-sdl-0.F.2nb17 △
- cglm-0.9.4          □
- check-0.15.2        
- clang-22.1.8nb2     ◎
- cmake-4.4.5         ○
- cmark-0.31.2        
- coreutils-9.12nb2   ◎
- curl-8.23.0         ◎
- cwrappers-20220403  
- dav1d-1.5.4         
- db4-4.8.30nb1       
- dbus-1.16.2nb5      
- digest-20220214     
- docbook-xml-4.5    
- docbook-xsl-1.79.2nb7 
- dos2unix-7.5.7      
- double-conversion-3.4.0 
- doxygen-1.18.0nb3   
- enca-1.22           
- enet-1.3.18        
- exiv2-0.28.9        
- expat-2.10.0       
- fastfetch-2.67.1nb5 
- ffmpeg4-4.4.8nb5    
- ffmpeg8-8.1.3nb2    
- fftw-3.3.11        
- fifechan-0.1.5nb16 
- fifengine-0.4.2nb38 △
- file-5.42           
- flac-1.5.0nb1       
- flex-2.6.4          
- fluidsynth-2.6.2    
- fmtlib-12.2.1      
- fontconfig-2.18.3   
- freecol-0.11.6      ◎
- freetype2-2.15.0    
- fribidi-1.0.18      
- ftgl-2.1.3rc5nb2    
- game-music-emu-0.6.5 
- gcc14-14.3.0nb3     △
- gcc15-15.3.0nb2     △
- gcc16-16.2.0        △
- gcem-1.18.0         
- gd-2.3.3nb20        
- gdbm-1.26           
- gdbm_compat-1.26   
- gdbus-codegen-2.90.1 
- gdk-pixbuf2-2.44.8nb3 
- getopt-1.1.6nb1     
- gettext-lib-1.0     
- gettext-tools-1.0   
- ghostscript-9.05nb51 
- ghostscript-agpl-10.08.0nb2 
- ghostscript-fonts-8.11nb3 
- giflib-6.1.3        
- gklib-0.0.1         
- glade-3.40.0nb28    
- glew-2.3.1          
- glib2-2.90.1        
- glib2-introspection-2.90.1nb2 
- glib2-tools-2.90.1  
- glibmm-2.66.10nb2   
- glpk-5.0            
- glu-9.0.3           
- gmp-6.3.0           
- gnucobol-3.2nb8     △
- gnunet-0.21.1nb19   ○
- gnunet-gtk-0.21.0nb26 ※Although the installation was successful, it does not work standalone due to compatibility between Haiku's HaiWay and pkgsrc version of Wayland. Can be activated via Broadway.
- gnupg2-2.5.24nb1    
- gnutls-3.8.13nb1    
- gobject-introspection-1.86.0nb6 
- googletest-1.18.0   
- gperf-3.3           
- gpgme-2.2.0         
- gpgmepp-2.1.0       
- graphite2-1.3.15    
- graphviz-16.1.0     
- grep-3.12nb4        
- groff-1.24.1nb4     
- gsettings-desktop-schemas-50.1nb3 
- gsl-2.8             
- gst-plugins1-base-1.28.9 
- gst-plugins1-good-1.28.9 
- gst-plugins1-libav-1.28.9 
- gstreamer1-1.28.9  
- gtar-1.35           
- gtar-base-1.35      
- gtar-info-1.35      
- gtk2+-2.24.33nb41   
- gtk3+-3.24.52nb5    
- gtkmm-2.24.5nb32    □
- gts-0.7.6nb10       
- gumbo-parser-0.14.1 
- harfbuzz-15.1.0     
- help2man-1.49.3     
- hicolor-icon-theme-0.18 ◎
- hwdata-0.413        
- icoutils-0.32.3nb5  
- icu-78.3            
- inih-63             
- intltool-0.51.0nb7  
- iso-codes-4.16.0   
- itstool-2.0.7nb5    
- jack-1.9.22nb1      △
- jansson-2.15.1      
- jasper-4.2.9        
- jbig2dec-0.20       
- jbigkit-2.1nb1      
- jose-14            □
- json-c-0.18        
- kotlin-2.2.0        ※By default, it is set so that it cannot be built on Haiku, but it can be installed. For instructions, see https://discuss.haiku-os.org/t/new-pkgsrc-ports-announcements/20443/42.
- kpathsea-6.4.2      
- ladspa-1.17nb6      
- lame-4.0nb1         
- lapack-3.12.1       
- lcms2-2.19.1nb1     
- lerc-4.3.0          
- libICE-1.1.2        
- libSM-1.2.6         
- libX11-1.8.14       
- libXScrnSaver-1.2.5nb1 
- libXau-1.0.12       
- libXaw-1.0.16       
- libXcomposite-0.4.7 
- libXcursor-1.2.3    
- libXdamage-1.1.7    
- libXdmcp-1.1.5      
- libXext-1.3.7      
- libXfixes-6.0.2    
- libXft-2.3.9        
- libXi-1.8.4        
- libXinerama-1.1.6nb1 
- libXmu-1.3.1        
- libXpm-3.5.20       
- libXrandr-1.5.5     
- libXrender-0.9.13   
- libXt-1.3.1         
- libXxf86vm-1.1.7nb1 
- libaom-3.15.3       
- libarchive-3.8.11  
- libass-0.17.5nb3    
- libassuan-3.0.2     
- libavif-1.4.2nb3    
- libb2-0.98.1nb1     
- libbind-6.0nb1      
- libbluray-1.5.0     □
- libcares-1.34.9     
- libcups-2.4.20      
- libde265-1.1.3nb2   
- libduktape-2.7.0    
- libepoxy-1.5.10nb2  
- libevent-2.1.13     
- libexecinfo-1.1nb1  
- libextractor-1.19nb4 
- libfetch-2.40nb6    
- libffcall-2.5      
- libffi-3.8.0        
- libgcrypt-1.12.4    
- libgpg-error-1.61   
- libgsf-1.14.60      
- libheif-1.23.7      
- libhidapi-0.15.0   
- libiconv-1.19       
- libidn-1.44         
- libidn2-2.3.8      
- libimagequant-2.18.0 
- libjpeg-turbo-3.2.1 
- libksba-1.8.1      
- liblo-0.31nb1       
- liblqr-0.4.3nb4     
- liblrdf-0.6.1nb25   
- libltc-1.3.1        
- libltdl-2.4.7       
- libmicrohttpd-1.0.3 
- libmikmod-3.3.16    
- libmpeg2-0.5.1     
- libmysofa-1.3.5     
- libnbcompat-20251029 
- libogg-1.3.6       
- libopus-1.6.1nb1    
- libopusenc-0.3      
- libpaper-2.2.8      
- libproxy-0.5.12nb6  
- libsamplerate-0.2.2nb6 
- libsigc++-2.10.8nb1 
- libsmf-1.3nb10      
- libsndfile-1.2.2nb3 
- libsodium-1.0.22    
- libtasn1-4.21.0     
- libtheora-1.2.0nb1  
- libtool-base-2.4.7nb1 
- libtool-fortran-2.4.7nb1 
- libunibreak-6.1     
- libunistring-1.5    
- libunwind-22.1.8nb1 
- libusb1-1.0.30nb1   
- libuuid-2.42.3      
- libuv-1.53.0nb1     
- libvdpau-1.4nb1     
- libvorbis-1.3.7    
- libvpx-1.17.0       
- libwebp-1.6.0nb3   
- libxcb-1.17.0       
- libxkbcommon-1.13.2 
- libxkbfile-1.2.0    
- libxml2-2.15.4     
- libxmp-4.7.0        
- libxshmfence-1.3.3  
- libxslt-1.1.45      
- libyaml-0.2.5       
- libzip-1.12.1nb1    
- lilv-0.28.0nb2      □
- litehtml-0.9nb2     
- lld-22.1.8nb1       
- llvm-22.1.8         ◎
- lmdb-1.0.3          
- lua51-5.1.5nb3      
- lua52-5.2.4nb1      
- lua54-5.4.9         
- luatex-1.24.0nb3    
- lv2-1.18.10nb19     
- lz4-1.11.0          
- lzo-2.10            
- mDNSResponder-2559.1.1nb1 
- mandoc-1.14.6nb3    
- md4c-0.5.3         
- megaglest-3.13.0nb58 ○
- megaglest-data-3.13.0 ◎
- meson-1.12.1nb1     
- metis-5.2.1         
- miniupnpc-2.2.4     
- mit-krb5-1.22.2     ○
- mktexlsr-2020       
- mm-common-1.0.8     
- mng-2.0.3nb1        
- mozilla-rootcerts-1.1.20260908nb2 ◎
- mp4v2-5.0.1nb1      
- mpdecimal-4.0.1     
- mpfi-1.5.4          
- mpfr-4.2.1          
- mpg123-1.33.7      
- naev-0.12.6nb13    △
- nasm-3.02          
- nativefiledialog-extended-1.4.1 
- nbpatch-20151107    
- ncurses-6.6         ◎
- netpbm-11.02.09nb8  
- nettle-4.0          
- nghttp2-1.71.0     
- ninja-build-1.13.2  
- noto-cjk-fonts-20240508 ◎
- npth-1.8            
- nspr-4.39           
- nss-3.132           
- openal-soft-1.25.2nb4 
- openblas-0.3.31nb1  
- openh264-2.7.0      
- openjpeg-2.5.4      
- openssl-3.6.5       
- opusfile-0.12nb3    
- orc-0.4.44          □
- p11-kit-0.26.5     
- p5-CPAN-Meta-Requirements-2.145nb1 
- p5-CPAN-Requirements-Dynamic-0.003 
- p5-Capture-Tiny-0.50nb2 
- p5-Class-Inspector-1.36nb7 
- p5-Clone-0.51       
- p5-Devel-CheckLib-1.16nb6 
- p5-Encode-Locale-1.05nb12 
- p5-ExtUtils-Config-0.010nb3 
- p5-ExtUtils-Helpers-0.028nb3 
- p5-ExtUtils-InstallPaths-0.015nb1 
- p5-File-Listing-6.16nb3 
- p5-File-ShareDir-1.118nb9 
- p5-File-ShareDir-Install-0.14nb4 
- p5-HTML-Parser-3.86 
- p5-HTML-Tagset-3.24nb3 
- p5-HTTP-Cookies-6.12 
- p5-HTTP-Daemon-6.17nb1 
- p5-HTTP-Date-6.08nb1 
- p5-HTTP-Message-7.04 
- p5-HTTP-Negotiate-6.01nb15 
- p5-IO-CaptureOutput-1.1105nb7 
- p5-IO-HTML-1.004nb6 
- p5-LWP-MediaTypes-6.05 
- p5-MIME-Base32-1.303nb10 
- p5-Module-Build-Tiny-0.053nb1 
- p5-Net-HTTP-6.24nb1 
- p5-TimeDate-2.35nb1 
- p5-Try-Tiny-0.32nb3 
- p5-URI-5.40         
- p5-WWW-RobotRules-6.03nb1 
- p5-XML-Parser-2.59nb1 
- p5-gettext-1.07nb11 
- p5-libwww-6.83nb1   
- pango-1.58.2nb3     
- pangomm-2.46.5nb3   □
- pax-20210219        
- pcre-8.45           
- pcre2-10.49         
- perl-5.44.0nb2      
- pforth-27           ◎
- physfs-3.2.0        
- pinentry-1.3.3      
- pioneer-20220203    △
- pixman-0.46.4       □
- pkg_install-20260227 ◎
- pkgconf-3.0.10      ◎
- png-1.6.59         ◎
- poppler-26.06.0nb5  
- poppler-cpp-26.06.0nb4 
- ptexenc-1.5.2       
- py314-Pillow-13.0.0 
- py314-Socks-1.7.1nb2 
- py314-aiodns-4.0.4  
- py314-aiohappyeyeballs-2.7.1 
- py314-aiohttp-3.14.5 
- py314-aiohttp-socks-0.12.0 
- py314-aiorpcX-0.25.0 
- py314-aiosignal-1.4.0 
- py314-alabaster-1.0.0nb1 
- py314-asn1-0.6.5    
- py314-attrs-26.1.0  
- py314-babel-2.18.0  
- py314-brotli-1.2.1  
- py314-brotlicffi-1.2.1.0nb1 
- py314-build-1.6.1   
- py314-calver-2025.10.20 
- py314-cares-5.2.1nb1 
- py314-certifi-2026.10.23 
- py314-cffi-2.1.1    
- py314-charset-normalizer-3.5.2 
- py314-click-8.5.1   
- py314-cparser-3.12  
- py314-cryptography-3.3.2nb8 
- py314-cython-3.3.1  
- py314-docutils-0.23 
- py314-ecdsa-0.19.2  
- py314-electrum_aionostr-0.1.0 
- py314-electrum_ecc-0.0.7 
- py314-expandvars-1.1.2 
- py314-flit_core-4.2.0 
- py314-frozenlist-1.8.0 
- py314-future-1.0.0  
- py314-gi-docgen-2026.1 
- py314-hatch-fancy-pypi-readme-25.1.0 
- py314-hatch-vcs-0.5.0 
- py314-hatchling-1.33.0 
- py314-idna-3.20    
- py314-imagesize-2.0.1 
- py314-installer-1.1.0 
- py314-jinja2-3.1.6  
- py314-jsonpatch-1.38 
- py314-jsonpointer-3.6 
- py314-legacy-cgi-2.6.4 
- py314-libxml2-2.15.4 
- py314-lxml-6.1.3    
- py314-mako-1.4.3    
- py314-markdown-3.11.3 
- py314-markupsafe-3.0.4 
- py314-multidict-7.2.1 
- py314-packaging-26.3 
- py314-pathspec-1.1.1 
- py314-pefile-2024.8.26nb1 
- py314-pkgconfig-1.6.0 
- py314-pluggy-1.7.0  
- py314-poetry-core-2.5.0 
- py314-propcache-0.5.4 
- py314-protobuf-7.36.2 
- py314-pybind11-3.1.0 
- py314-pygments-2.21.0 
- py314-pyparsing-3.3.3 
- py314-pypng-0.20220715.0nb1
- py314-pyproject_hooks-1.3.3 
- py314-python-socks-3.2.1 
- py314-qrcode-8.2nb1 
- py314-rdflib-7.6.0  
- py314-renpy-8.5.3nb3 
- py314-requests-2.34.2 
- py314-roman_numerals-4.1.0 
- py314-rsa-4.9.1nb1  
- py314-scikit-build-core-1.1.2 
- py314-semantic_version-2.10.0nb1 
- py314-setuptools-84.2.1 
- py314-setuptools-rust-1.13.0 
- py314-setuptools_scm-10.3.4 
- py314-six-1.17.0    
- py314-smartypants-2.0.2 
- py314-snowballstemmer-3.1.1 
- py314-sphinx-9.1.1  
- py314-sphinx-rtd-theme-3.1.0 
- py314-sphinxcontrib-applehelp-2.0.0nb1 
- py314-sphinxcontrib-devhelp-2.0.0nb1 
- py314-sphinxcontrib-htmlhelp-2.1.0nb1 
- py314-sphinxcontrib-jquery-4.1nb3 
- py314-sphinxcontrib-jsmath-2.0.0 
- py314-sphinxcontrib-qthelp-2.0.0nb1 
- py314-sphinxcontrib-serializinghtml-2.0.0nb1 
- py314-tomlkit-0.15.2 
- py314-trove-classifiers-2026.9.21.13 
- py314-typogrify-2.1.0 
- py314-urllib3-2.8.0 
- py314-vcs-versioning-2.6.0 
- py314-websockets-17.4 
- py314-xcbgen-1.17.0 
- py314-yaml-6.0.3    
- py314-yarl-1.25.1   
- py314-zstandard-0.25.0 
- python314-3.14.10   
- qrencode-4.1.1      
- qt6-qtbase-6.11.3   
- qt6-qtdeclarative-6.11.3nb1 
- qt6-qtimageformats-6.11.3nb1 
- qt6-qtlanguageserver-6.11.3nb1 
- qt6-qtshadertools-6.11.3nb1 
- qt6-qtsvg-6.11.3nb1 
- qt6-qttools-6.11.3nb1 
- qt6-qttranslations-6.11.3nb1 
- raptor2-2.0.16nb18  
- raqm-0.11.0nb3      
- re2c-4.6            
- readline-8.3nb1     
- rhash-1.4.6         
- rubberband-4.0.0nb1 △□
- serd-0.32.10        □
- shared-mime-info-2.4nb10 
- smpeg-0.4.5nb1      
- sord-0.16.22nb3     □
- soundtouch-2.3.1    
- spdlog-1.17.0       
- speex-1.2.1         
- sqlite3-3.54.1     
- sratom-0.6.22nb2    □
- suil-0.10.26nb5     □
- suitesparse-7.14.1  
- swig-1.3.38nb4      
- swig3-3.0.12nb5    
- taglib-2.3.2        
- taisei-1.4.2nb10    ○
- tex-amsfonts-3.04nb1 
- tex-amsmath-2.17z   
- tex-atveryend-1.12  
- tex-auxhook-1.6     
- tex-avantgar-2021   
- tex-babel-26.5      
- tex-bookman-2021    
- tex-booktabs-1.61803398nb1 
- tex-carlisle-2021   
- tex-charter-2010    
- tex-cm-2018.49028nb1 
- tex-colortbl-1.0k   
- tex-courier-2021    
- tex-ctablestack-1.0 
- tex-dehyph-2018     
- tex-dvips-2020      
- tex-enumitem-3.11   
- tex-epstopdf-pkg-2.11 
- tex-etex-2.1.31600 
- tex-etex-pkg-2.7    
- tex-fancyvrb-4.6    
- tex-firstaid-20251101a 
- tex-fp-2.1d        
- tex-fpl-1.003      
- tex-graphics-2026   
- tex-graphics-cfg-2016.41448 
- tex-graphics-def-2025 
- tex-grfext-1.3      
- tex-grffile-2.1    
- tex-helvetic-2021   
- tex-hypdoc-1.19     
- tex-hyph-utf8-2026  
- tex-hyphen-base-2026 
- tex-iftex-1.0g      
- tex-infwarerr-1.5   
- tex-knuth-lib-2021  
- tex-kpathsea-2026   
- tex-kvdefinekeys-1.6 
- tex-kvoptions-3.15nb1 
- tex-kvsetkeys-1.19  
- tex-l3backend-2026  
- tex-l3kernel-2026   
- tex-labels-0.13    
- tex-latex-20251101  
- tex-latex-bin-2026  
- tex-latex-fonts-2013 
- tex-latexconfig-2023 
- tex-lm-2.005        
- tex-ltxcmds-1.26    
- tex-lua-uni-algos-0.5 
- tex-luahbtex-1.18.0 
- tex-lualibs-2.76    
- tex-luaotfload-3.29 
- tex-luatex-1.24.0   
- tex-luatexbase-1.3nb2 
- tex-mathpazo-1.003.52663 
- tex-ncntrsbk-2021   
- tex-oberdiek-2025   
- tex-palatino-2021   
- tex-pdftex-2026     
- tex-pdftexcmds-0.33 
- tex-pgf-3.1.11a     
- tex-plain-3.1415926535 
- tex-psnfss-9.3nb1   
- tex-qrcode-1.51     
- tex-symbol-2021     
- tex-tex-ini-files-2026 
- tex-texlive-scripts-2026 
- tex-texlive-scripts-doc-2026 
tex-texlive.infra-2026 
tex-times-2021      
tex-tools-20251101  
tex-underscore-2010 
tex-unicode-data-1.19 
tex-updmap-map-2020 
tex-xcolor-3.02     
tex-xkeyval-2.10    
tex-zapfchan-2021   
tex-zapfding-2021   
tidy-5.8.0          
tiff-4.7.2          
tinyxml-2.6.2nb2    
tradcpp-0.5.3       
txt2man-1.5.6       
unknown-horizons-2019.1nb5 
urw-fonts-2.0nb1    
utf8-cpp-4.2.1      
vala-0.56.19nb3     
valyriatear-1.1.0nb18 
vamp-plugin-sdk-2.10.0nb5 
violetland-0.5nb28  ※The installation was successful, but it does not work properly, so we are creating an additional patch.
vulkan-headers-1.4.363.0 
wavpack-5.9.0      
web2c-2026nb3       
wxGTK30-3.0.5.1nb27 ○
x264-20250608      
x265-4.2nb1         
xcb-proto-1.17.0nb6 
xcb-util-0.4.1      
xcb-util-cursor-0.1.6 
xcb-util-image-0.4.1 
xcb-util-keysyms-0.4.1 
xcb-util-renderutil-0.3.10 
xcb-util-wm-0.4.2nb1 
xkbcomp-1.5.0       
xkeyboard-config-2.49 
xmlcatmgr-2.2nb1    
xmlstarlet-1.6.1nb14 
xmlto-0.0.29nb3    
xorg-util-macros-1.20.2 
xorgproto-2026.1    
xtrans-1.6.0        
xvidcore-1.3.7nb1   
xxhash-0.8.4        
xz-5.8.4            
yasm-1.3.0          
yyjson-0.13.0       
zeromq-4.3.5nb1     
zig-0.17.1          ○
zip-3.0nb3          
zix-0.8.2nb3        □
zstd-1.5.7nb1       
zziplib-0.13.80     
