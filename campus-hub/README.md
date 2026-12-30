# Campus Hub

**Ahmed Amr** · University team project · Flask and MySQL

Campus Hub lets students discover and register for events. Clubs can organize approved events and track attendance, and administrators can review club and event activity.

## My contribution

I implemented student authentication and profile management, including registration, sign-in, profile editing, club subscriptions, and upcoming-event notifications. I also worked on event-form and query tests for the Bonus release.

## Versions

| Version | Setup |
| --- | --- |
| [Phase 5](phase5/) | [Run and test Phase 5](phase5/RUN.md) |
| [Bonus](bonus/) | [Run and test Bonus](bonus/RUN.md) |

Both versions use fictional accounts under the reserved campus.example domain for public demonstration. Each version has its own dependencies, MySQL schema, seed data, and Docker Compose configuration. Copy its `.env.example` to `.env`, choose unique development credentials, and use a separate database volume for each version.
