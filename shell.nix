with import <nixpkgs> {};
pkgs.mkShell {
	name = "env";
	nativeBuildInputs = [
		gcc
        gdb
	];
	buildInputs = [ sdl3 ];
}

