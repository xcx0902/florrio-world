import { readFileSync } from 'node:fs';

// Preserve the source strings; dungeon groups are comma-delimited in this build.
const config = JSON.parse(
  readFileSync(new URL('../../reference/2026-12-06/embedded/m28n.json', import.meta.url)),
);
export const regions = Object.freeze([...config.regions]);
export const routes = Object.freeze(
  config.matrix.map((row) =>
    Object.freeze({
      id: row.id,
      sourceEndpoint: row.endpoint,
      deployedEndpoint: row.endpoint + '-green',
      sourceTags: { ...row.tags },
      dungeons: row.tags.dungeon.split(','),
      implemented: row.id === 'map-0',
    }),
  ),
);

export function localServer() {
  return { id: 'world-map-0', ipv4: '127.0.0.1', ipv6: '::1' };
}

// null means this is not a recovered discovery route. Other maps explicitly have
// no local servers until their World stages implement them.
export function discoveryResponse(pathname) {
  if (pathname === '/world/discovery/endpoint/latency/findEach/') {
    return {
      status: 200,
      body: {
        servers: Object.fromEntries(
          regions.map((region) => [
            region,
            { id: 'world-latency', ipv4: '127.0.0.1', ipv6: '::1' },
          ]),
        ),
      },
    };
  }
  const endpoint = /^\/world\/discovery\/endpoint\/(florrio-map-[0-9]-green)\/findEach\/$/.exec(
    pathname,
  );
  if (endpoint) {
    const route = routes.find((row) => row.deployedEndpoint === endpoint[1]);
    return {
      status: 200,
      body: {
        servers: route?.implemented
          ? Object.fromEntries(regions.map((region) => [region, localServer()]))
          : {},
      },
    };
  }
  const server = /^\/world\/discovery\/server\/([a-zA-Z0-9_-]{1,64})\/?$/.exec(pathname);
  if (server) {
    return server[1] === 'world-map-0'
      ? { status: 200, body: localServer() }
      : { status: 404, body: { error: 'Unknown local World server ID' } };
  }
  return null;
}
