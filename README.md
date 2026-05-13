# tya-gtk4

GTK4 bindings for Tya native packages.

## Requirements

- Tya with native package support
- GTK4 development files discoverable with `pkg-config gtk4`

## Usage

```toml
[dependencies]
gtk4 = { git = "https://github.com/komagata/tya-gtk4", tag = "v0.1.0" }
```

```tya
import gtk4

class Hello
  static activate = app ->
    window = Window.new(app)
    window.set_title("Hello Tya GTK4")
    window.set_child(Label.new("Hello Tya"))
    window.present()

app = Application.new("org.example.Hello")
app.on_activate(Hello.activate)
app.run(args())
```

## Development

```sh
pkg-config --exists gtk4
tya install
tya doctor native
tya test
tya run examples/hello.tya
tya run examples/settings_panel.tya
```
