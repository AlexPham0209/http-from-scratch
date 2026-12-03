{
  description = "HTTP From Scratch";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let 
      pkgs = nixpkgs.legacyPackages."x86_64-linux";
    in {
      devShells."x86_64-linux".default = pkgs.mkShell { 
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
