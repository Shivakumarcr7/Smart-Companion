// =====================================================
// services.dart
// Core background logic: listens to phone notifications,
// media sessions, battery and calls, then POSTs JSON to
// the ESP8266 Smart Companion dashboard.
// =====================================================

import 'dart:async';
import 'dart:convert';
import 'package:http/http.dart' as http;
import 'package:battery_plus/battery_plus.dart';
import 'package:phone_state/phone_state.dart';
import 'package:notification_listener_service/notification_listener_service.dart';
import 'package:notification_listener_service/notification_event.dart';
import 'package:shared_preferences/shared_preferences.dart';

/// Packages that represent media players - used to route a notification
/// to the /music endpoint instead of /notify.
const Set<String> mediaPackages = {
  'com.spotify.music',
  'com.google.android.apps.youtube.music',
  'com.google.android.music',
  'com.gaana',
  'in.startv.hotstar',
};

/// Well-known messaging apps - forwarded as normal notifications with
/// a friendly title (extend this map as needed).
const Map<String, String> knownApps = {
  'com.whatsapp': 'WhatsApp',
  'org.telegram.messenger': 'Telegram',
  'com.google.android.gm': 'Gmail',
  'com.android.mms': 'SMS',
  'com.instagram.android': 'Instagram',
  'com.discord': 'Discord',
  'com.linkedin.android': 'LinkedIn',
  'com.github.android': 'GitHub',
  'com.google.android.calendar': 'Calendar',
};

class EspDashboardClient {
  static const String _prefsKey = 'esp_ip_address';
  String? _cachedIp;

  /// Try mDNS hostname first, then fall back to a cached / scanned IP.
  Future<String?> discoverEsp() async {
    // 1) mDNS hostname configured in the firmware (config.h OTA_HOSTNAME)
    const mdnsUrl = 'http://smart-companion.local';
    if (await _probe(mdnsUrl)) return mdnsUrl;

    // 2) Previously cached IP
    final prefs = await SharedPreferences.getInstance();
    final cached = prefs.getString(_prefsKey);
    if (cached != null && await _probe('http://$cached')) {
      _cachedIp = cached;
      return 'http://$cached';
    }

    // 3) Last resort: scan the /24 subnet (slow - only run occasionally)
    final subnetBase = await _guessSubnetBase();
    if (subnetBase != null) {
      for (int i = 2; i < 255; i++) {
        final ip = '$subnetBase.$i';
        if (await _probe('http://$ip', timeoutMs: 150)) {
          await prefs.setString(_prefsKey, ip);
          return 'http://$ip';
        }
      }
    }
    return null;
  }

  Future<bool> _probe(String base, {int timeoutMs = 800}) async {
    try {
      final res = await http
          .get(Uri.parse('$base/battery'))
          .timeout(Duration(milliseconds: timeoutMs));
      // Any HTTP response (even 400) proves the board is reachable.
      return res.statusCode > 0;
    } catch (_) {
      return false;
    }
  }

  Future<String?> _guessSubnetBase() async {
    // network_info_plus can supply the phone's own WiFi IP; reuse its /24.
    // Kept minimal here - wire up NetworkInfo().getWifiIP() in production.
    return null;
  }

  Future<void> _post(String endpoint, Map<String, dynamic> body) async {
    final base = _cachedIp != null ? 'http://$_cachedIp' : await discoverEsp();
    if (base == null) return; // board not reachable - drop silently

    try {
      await http
          .post(
            Uri.parse('$base$endpoint'),
            headers: {'Content-Type': 'application/json'},
            body: jsonEncode(body),
          )
          .timeout(const Duration(seconds: 3));
    } catch (_) {
      // Network hiccup - next event will retry
    }
  }

  Future<void> sendNotification(String title, String sender, String text) =>
      _post('/notify', {'title': title, 'sender': sender, 'text': text});

  Future<void> sendMusic(String song, String artist, bool playing, int level) =>
      _post('/music', {
        'song': song,
        'artist': artist,
        'playing': playing,
        'level': level,
      });

  Future<void> sendBattery(int percent) => _post('/battery', {'battery': percent});

  Future<void> sendCall(String name) => _post('/call', {'name': name});
}

class CompanionService {
  final EspDashboardClient client = EspDashboardClient();
  StreamSubscription<ServiceNotificationEvent>? _notifSub;
  StreamSubscription<PhoneState>? _callSub;
  Timer? _batteryTimer;

  Future<void> start() async {
    await _requestNotificationAccess();
    _listenNotifications();
    _listenCalls();
    _listenBattery();
  }

  Future<void> _requestNotificationAccess() async {
    final granted = await NotificationListenerService.isPermissionGranted();
    if (!granted) {
      await NotificationListenerService.requestPermission();
    }
  }

  void _listenNotifications() {
    _notifSub = NotificationListenerService.notificationsStream.listen((event) {
      final pkg = event.packageName ?? '';
      final title = event.title ?? '';
      final text = event.content ?? '';

      if (mediaPackages.contains(pkg)) {
        // Heuristic: media notifications usually carry "Song - Artist" or
        // separate title/text fields depending on the player.
        final song = title;
        final artist = text;
        client.sendMusic(song, artist, true, 70);
        return;
      }

      final friendlyName = knownApps[pkg] ?? pkg;
      client.sendNotification(friendlyName, title, text);
    });
  }

  void _listenCalls() {
    _callSub = PhoneState.stream.listen((state) {
      if (state.status == PhoneStateStatus.CALL_INCOMING) {
        client.sendCall(state.number ?? 'Unknown');
      }
    });
  }

  void _listenBattery() {
    final battery = Battery();
    _batteryTimer = Timer.periodic(const Duration(minutes: 5), (_) async {
      final level = await battery.batteryLevel;
      client.sendBattery(level);
    });
  }

  void dispose() {
    _notifSub?.cancel();
    _callSub?.cancel();
    _batteryTimer?.cancel();
  }
}
