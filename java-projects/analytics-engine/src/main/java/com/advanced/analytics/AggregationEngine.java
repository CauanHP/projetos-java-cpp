package com.advanced.analytics;

import java.util.concurrent.*;
import java.util.Map;
import java.util.HashMap;

/**
 * Real-time aggregation engine for streaming analytics
 */
public class AggregationEngine {
    private final Map<String, TimeSeriesWindow> windows;
    private final ScheduledExecutorService scheduler;
    
    public AggregationEngine() {
        this.windows = new ConcurrentHashMap<>();
        this.scheduler = Executors.newScheduledThreadPool(2);
    }
    
    public void addMetric(String metricName, double value) {
        TimeSeriesWindow window = windows.computeIfAbsent(
            metricName, 
            k -> new TimeSeriesWindow(10000, 60000) // 60s window
        );
        window.add(value, System.currentTimeMillis());
    }
    
    public MetricsSnapshot getSnapshot(String metricName) {
        TimeSeriesWindow window = windows.get(metricName);
        if (window == null) {
            return null;
        }
        
        return new MetricsSnapshot(
            window.getCount(),
            window.getSum(),
            window.getAverage(),
            window.getMin(),
            window.getMax()
        );
    }
    
    public ScheduledFuture<?> startReporting(long intervalMs) {
        return scheduler.scheduleAtFixedRate(() -> {
            System.out.println("\n=== Real-Time Metrics ===");
            windows.forEach((name, window) -> {
                MetricsSnapshot snapshot = new MetricsSnapshot(
                    window.getCount(),
                    window.getSum(),
                    window.getAverage(),
                    window.getMin(),
                    window.getMax()
                );
                System.out.println(name + ": " + snapshot);
            });
        }, intervalMs, intervalMs, TimeUnit.MILLISECONDS);
    }
    
    public void shutdown() {
        scheduler.shutdown();
    }
    
    public static class MetricsSnapshot {
        private final int count;
        private final double sum;
        private final double average;
        private final double min;
        private final double max;
        
        public MetricsSnapshot(int count, double sum, double average, double min, double max) {
            this.count = count;
            this.sum = sum;
            this.average = average;
            this.min = min;
            this.max = max;
        }
        
        @Override
        public String toString() {
            return String.format("Count=%d, Avg=%.2f, Min=%.2f, Max=%.2f, Sum=%.2f",
                count, average, min, max, sum);
        }
    }
}



