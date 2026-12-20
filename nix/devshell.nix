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
          jq
          (lib.getDev gtest)

          cargo
          rustc
          rust-analyzer
          clippy

          go
          gopls
          delve

          python3
        ];
        commands = [
          {
            name = "gen-zed-debug";
            help = "Build C++ tests and regenerate .zed/debug.json from CTest";
            command = ''
              cd "$PRJ_ROOT"
              [[ -f build/CMakeCache.txt ]] || cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
              cmake --build build

              mkdir -p .zed
              tmp=$(mktemp .zed/debug.json.XXXXXX)
              trap 'rm -f "$tmp"' EXIT
              ctest --test-dir build --show-only=json-v1 | jq -e '
                .tests | map(
                  (.command[0] | split("/") | last) as $target | {
                    label: "Debug \(.name)",
                    adapter: "CodeLLDB",
                    request: "launch",
                    build: {
                      command: "cmake",
                      args: ["--build", "build", "--target", $target],
                      cwd: "$ZED_WORKTREE_ROOT"
                    },
                    program: "$ZED_WORKTREE_ROOT/build/\($target)",
                    args: .command[1:],
                    cwd: "$ZED_WORKTREE_ROOT/build"
                  }
                ) | select(length > 0)
              ' > "$tmp"
              mv "$tmp" .zed/debug.json
            '';
          }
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
