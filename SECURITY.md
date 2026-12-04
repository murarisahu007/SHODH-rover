# Hardware & Software Safety Policy

## Physical Rover Safety
- **Emergency Killswitch:** Always verify the `SPACEBAR` / `EMERGENCY KILLSWITCH` (`K` command) cuts motor PWM before running autonomous tests on elevated surfaces.
- **Battery Safety:** Use a `10A` inline fuse on the `11.1V` 3S LiPo battery and never discharge below `9.9V` (`3.3V/cell`).
- **Network Exposure:** When using `cloudflared` quick tunnels, treat the generated `https://*.trycloudflare.com` URL as a live physical control link and stop `rover-cloud.service` when the rover is unattended.
