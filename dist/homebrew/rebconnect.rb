cask "rebconnect" do
  arch arm: "arm64", intel: "amd64"

  version "@VERSION@"
  sha256 arm:   "@SHA256_ARM64@",
         intel: "@SHA256_AMD64@"

  url "https://github.com/rebeccapanel/RebConnect/releases/download/#{version}/RebConnect-#{version}-macos-#{arch}.zip"
  name "RebConnect"
  desc "Cross-platform GUI proxy utility powered by sing-box"
  homepage "https://github.com/rebeccapanel/RebConnect"

  # The app needs macOS 14.4 (Qt 6.12); Homebrew has no minor-version floor, and LSMinimumSystemVersion refuses 14.0-14.3.
  depends_on macos: :sonoma

  app "RebConnect/RebConnect.app"

  # Releases are ad-hoc signed, not notarized, so Gatekeeper refuses a quarantined first launch.
  postflight_steps do
    run "/usr/bin/xattr",
        args:         ["-dr", "com.apple.quarantine", "{{appdir}}/RebConnect.app"],
        print_stderr: false
  end

  zap trash: "~/Library/Preferences/RebConnect"

  caveats <<~EOS
    RebConnect is not notarized by Apple. This cask removes the quarantine attribute
    from #{appdir}/RebConnect.app so that it opens without a Gatekeeper prompt.

    Tun mode asks for your password to make RebConnectCore setuid root. Each upgrade
    replaces the app, so RebConnect asks again after it.
  EOS
end
