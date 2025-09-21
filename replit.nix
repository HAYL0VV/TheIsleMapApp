{ pkgs }: {
	deps = [
   pkgs.jsoncpp
   pkgs.wayland-protocols
   pkgs.wayland
   pkgs.xorg.libXinerama
   pkgs.xorg.libXi
   pkgs.xorg.libXcursor
   pkgs.xorg.libXrandr
   pkgs.xorg.libXext
   pkgs.xorg.libX11
   pkgs.freetype
   pkgs.glew
   pkgs.glfw
   pkgs.pkg-config
   pkgs.cmake
		pkgs.clang
		pkgs.ccls
		pkgs.gdb
		pkgs.gnumake
	];
}