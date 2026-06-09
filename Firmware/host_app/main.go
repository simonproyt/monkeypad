package main

import (
	"fmt"
	"log"
	"time"
	"strings"

	"github.com/Pauloo27/go-mpris"
	"github.com/godbus/dbus/v5"
	"github.com/karalabe/hid"
	"github.com/shirou/gopsutil/v3/cpu"
	"github.com/shirou/gopsutil/v3/mem"
	"github.com/itchyny/volume-go"
)

func getSongStr(conn *dbus.Conn) string {
	names, err := mpris.List(conn)
	if err != nil || len(names) == 0 {
		return "No music playing"
	}
	
	player := mpris.New(conn, names[0])
	status, err := player.GetPlaybackStatus()
	if err != nil || status != mpris.PlaybackPlaying {
		return "Music paused"
	}

	metadata, err := player.GetMetadata()
	if err != nil {
		return "Unknown song"
	}

	artist := "Unknown"
	if artists, ok := metadata["xesam:artist"].([]string); ok && len(artists) > 0 {
		artist = artists[0]
	}
	
	title := "Unknown"
	if t, ok := metadata["xesam:title"].(string); ok {
		title = t
	}

	return fmt.Sprintf("%s - %s", title, artist)
}

func main() {
	fmt.Println("Monkeypad Host Daemon Starting...")

	// Find the keyboard
	var keyboard *hid.Device
	devices := hid.Enumerate(0xFEED, 0x0001)
	if len(devices) == 0 {
		log.Fatal("Could not find Monkeypad (VID: 0xFEED, PID: 0x0001)")
	}
	
	var err error
	keyboard, err = devices[0].Open()
	if err != nil {
		log.Fatalf("Failed to open Monkeypad: %v", err)
	}
	defer keyboard.Close()

	// Connect to DBus for MPRIS (Music)
	conn, err := dbus.SessionBus()
	if err != nil {
		log.Printf("Warning: Failed to connect to DBus: %v", err)
	}

	fmt.Println("Connected to Monkeypad. Sending data...")

	for {
		// Get CPU Usage
		cpuPercents, _ := cpu.Percent(0, false)
		cpuUsage := uint8(0)
		if len(cpuPercents) > 0 {
			cpuUsage = uint8(cpuPercents[0])
		}

		// Get RAM Usage
		vMem, _ := mem.VirtualMemory()
		ramUsage := uint8(vMem.UsedPercent)

		// Get Music
		songStr := "No DBUS"
		if conn != nil {
			songStr = getSongStr(conn)
		}
		
		if len(songStr) > 21 {
			songStr = songStr[:21]
		} else {
			// Pad with spaces
			songStr = songStr + strings.Repeat(" ", 21-len(songStr))
		}

		// Get System Volume
		vol, err := volume.GetVolume()
		if err != nil {
			vol = 0
		}
		pcVolume := uint8(vol)

		// Prepare 32-byte packet
		// [0] = 0x00 (Report ID for HID)
		// [1] = 0x01 (Magic byte for our QMK code)
		// [2] = CPU
		// [3] = RAM
		// [4..24] = Song String (21 bytes)
		// [25] = System Volume (0-100)
		data := make([]byte, 33)
		data[0] = 0x00 // Report ID
		data[1] = 0x01 // Magic byte 0x01
		data[2] = cpuUsage
		data[3] = ramUsage
		copy(data[4:], []byte(songStr))
		data[25] = pcVolume

		_, err := keyboard.Write(data)
		if err != nil {
			log.Printf("Failed to write to keyboard: %v", err)
		}

		time.Sleep(1 * time.Second)
	}
}
