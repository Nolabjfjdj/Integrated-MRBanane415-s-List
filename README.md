# Integrated MRBanane415's List

A Geode mod that displays the personal Geometry Dash lists managed on [MRBANANE415'S LIST](https://mrbanane415slist.vercel.app).

## Tabs

- **Objectifs**: levels added from the website admin panel. This tab opens by default.
- **Mes Hardest**: levels marked as completed at 100% on the website, in the configured hardest order.
- **Hardest All**: every level recorded on the website, in its configured order.

The mod retrieves level IDs from the website API and asks Geometry Dash to load the actual online levels.

## Website API

The mod reads:

`https://mrbanane415slist.vercel.app/api/integrated-list`

## Logo

Add your image as `logo.png` at the repository root. Geode uses that same file as the mod logo and as the button sprite. A built-in Geometry Dash icon remains as a fallback until the file is added.

## Build

Requires Geode SDK 6.1.0 and Geometry Dash 2.2091. GitHub Actions builds Android, iOS, Windows, and macOS targets.

## Credits

The menu integration and online-level loading approach are inspired by [Integrated Demonlist](https://github.com/hiimjasmine00/IntegratedDemonlist) by hiimjasmine00. That project is licensed under MIT. This project does not include its AREDL or Pemonlist data.

The original project's MIT license notice is retained in [LICENSE](LICENSE).
