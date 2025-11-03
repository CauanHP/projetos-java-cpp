package com.advanced.analytics;

import java.util.concurrent.ArrayBlockingQueue;
import java.util.Iterator;

/**
 * Sliding window for time-series data analysis
 */
public class TimeSeriesWindow {
    private final ArrayBlockingQueue<DataPoint> window;
    private final long windowSizeMs;
    private double sum = 0.0;
    private int count = 0;
    
    public TimeSeriesWindow(int maxSize, long windowSizeMs) {
        this.window = new ArrayBlockingQueue<>(maxSize);
        this.windowSizeMs = windowSizeMs;
    }
    
    public synchronized void add(double value, long timestamp) {
        DataPoint point = new DataPoint(value, timestamp);
        
        // Remove old points outside window
        long cutoff = timestamp - windowSizeMs;
        Iterator<DataPoint> it = window.iterator();
        while (it.hasNext()) {
            DataPoint p = it.next();
            if (p.timestamp < cutoff) {
                window.remove(p);
                sum -= p.value;
                count--;
            } else {
                break;
            }
        }
        
        // Add new point
        if (window.offer(point)) {
            sum += value;
            count++;
        }
    }
    
    public synchronized double getAverage() {
        return count > 0 ? sum / count : 0.0;
    }
    
    public synchronized double getSum() {
        return sum;
    }
    
    public synchronized int getCount() {
        return count;
    }
    
    public synchronized double getMax() {
        return window.stream()
                .mapToDouble(p -> p.value)
                .max()
                .orElse(0.0);
    }
    
    public synchronized double getMin() {
        return window.stream()
                .mapToDouble(p -> p.value)
                .min()
                .orElse(0.0);
    }
    
    private static class DataPoint {
        final double value;
        final long timestamp;
        
        DataPoint(double value, long timestamp) {
            this.value = value;
            this.timestamp = timestamp;
        }
    }
}



