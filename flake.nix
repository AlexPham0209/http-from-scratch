{
  description = "HTTP From Scratch";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let 
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
    in {
      devShells.${system}.default = pkgs.mkShell { 
        stdenv = pkgs.clangStdenv; 
        packages = with pkgs; [
          nixfmt
          just
          cmake
          clang-tools
          ninja
        ];
      };
    };
}
