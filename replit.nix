{ pkgs }: {
	deps = [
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