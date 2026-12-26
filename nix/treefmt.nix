{
  perSystem = {
    # should be covered by pre-commit
    treefmt = {
      flakeCheck = false;

      settings.on-unmatched = "warn";
      settings.excludes = [
        ".clang-format"
        ".clangd"
        "**/go.mod"
        "**/go.sum"
      ];

      # cpp
      programs.clang-format.enable = true;

      # cmake
      programs.cmake-format.enable = true;

      # nix
      programs.nixfmt.enable = true;

      # sh
      programs.shfmt.enable = true;
      programs.shellcheck.enable = true;
      settings.formatter.shfmt.includes = [ ".envrc" ];
      settings.formatter.shellcheck.includes = [ ".envrc" ];

      # rust
      programs.rustfmt.enable = true;

      # python
      programs.ruff.enable = true;

      # toml
      programs.taplo.enable = true;

      # go
      programs.goimports.enable = true;
    };
  };
}
