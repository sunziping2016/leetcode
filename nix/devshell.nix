{
  perSystem =
    {
      config,
      pkgs,
      lib,
      ...
    }:
    {
      devshells.default = {
        devshell.startup.pre-commit-hook.text = config.pre-commit.installationScript;
        devshell.packages = with pkgs; [
          cmake
          ninja
          gcc
          clang-tools
          gdb
          (lib.getDev gtest)

          cargo
          rustc
          rust-analyzer
          clippy

          go
          gopls
          delve
        ];
        env = [
          {
            name = "CMAKE_PREFIX_PATH";
            eval = "$DEVSHELL_DIR";
          }
          {
            name = "RUST_SRC_PATH";
            value = "${pkgs.rustPlatform.rustLibSrc}";
          }
        ];
      };
    };
}
