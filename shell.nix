with import <nixpkgs> {};
pkgs.mkShell {
	name = "env";
	nativeBuildInputs = [
		gcc
        gdb
        clang
        bear
	];
	buildInputs = [ sdl3 ];
}

