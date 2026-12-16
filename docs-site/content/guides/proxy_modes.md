+++
title = "System Proxy and Tun mode"
description = "Choose between the system proxy and Tun mode."
weight = 20
toc = true
+++

## System proxy {#system-proxy}

`System Proxy` sets the proxy of the operating system to RebConnect's mixed port. Programs that respect the system proxy, such as browsers, go through it. Programs that ignore it do not.

## Tun mode {#tun}

`Tun Mode` creates a virtual network adapter and sends the traffic of the whole computer through it, including DNS queries and programs that ignore proxy settings.

Tun mode needs the core to run with administrator (Windows) or root (Linux and macOS) rights. RebConnect asks for them the first time. If you decline, Tun mode stays off.

## Which one {#which-mode}

Use the system proxy for browsing. Use Tun mode when a program does not follow the system proxy, for games, or when you want everything to be covered. You can turn both on together.
