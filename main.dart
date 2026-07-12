import 'package:flutter/material.dart';
import 'services.dart';

void main() {
  runApp(const SmartCompanionApp());
}

class SmartCompanionApp extends StatelessWidget {
  const SmartCompanionApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Smart Companion',
      theme: ThemeData(
        useMaterial3: true,
        colorScheme: ColorScheme.fromSeed(seedColor: Colors.indigo),
      ),
      home: const HomeScreen(),
    );
  }
}

class HomeScreen extends StatefulWidget {
  const HomeScreen({super.key});

  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> {
  final CompanionService _service = CompanionService();
  bool _running = false;
  String _status = 'Stopped';

  Future<void> _toggle() async {
    if (_running) {
      _service.dispose();
      setState(() { _running = false; _status = 'Stopped'; });
      return;
    }

    setState(() => _status = 'Requesting permissions...');
    await _service.start();
    setState(() { _running = true; _status = 'Running - syncing with dashboard'; });
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('Smart Companion')),
      body: Center(
        child: Padding(
          padding: const EdgeInsets.all(24),
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              Icon(
                _running ? Icons.bluetooth_connected : Icons.bluetooth_disabled,
                size: 72,
                color: _running ? Colors.green : Colors.grey,
              ),
              const SizedBox(height: 16),
              Text(_status, style: Theme.of(context).textTheme.titleMedium),
              const SizedBox(height: 32),
              FilledButton.icon(
                onPressed: _toggle,
                icon: Icon(_running ? Icons.stop : Icons.play_arrow),
                label: Text(_running ? 'Stop syncing' : 'Start syncing'),
              ),
              const SizedBox(height: 12),
              const Text(
                'Requires Notification Access permission.\n'
                'Board must be on the same WiFi network.',
                textAlign: TextAlign.center,
                style: TextStyle(color: Colors.grey),
              ),
            ],
          ),
        ),
      ),
    );
  }
}
