package com.advanced.queue;

import java.util.concurrent.*;

/**
 * High-performance distributed message queue
 */
public class MessageQueue {
    private final ConcurrentHashMap<String, BlockingQueue<Message>> topics;
    private final ExecutorService consumerExecutor;
    
    public MessageQueue() {
        this.topics = new ConcurrentHashMap<>();
        this.consumerExecutor = Executors.newCachedThreadPool();
    }
    
    public void publish(String topic, Object payload) {
        Message message = new Message(topic, payload);
        BlockingQueue<Message> queue = topics.computeIfAbsent(
            topic, 
            k -> new LinkedBlockingQueue<>()
        );
        queue.offer(message);
    }
    
    public CompletableFuture<Message> consume(String topic, long timeoutMs) {
        CompletableFuture<Message> future = new CompletableFuture<>();
        
        consumerExecutor.execute(() -> {
            BlockingQueue<Message> queue = topics.get(topic);
            if (queue == null) {
                future.completeExceptionally(new IllegalArgumentException("Topic not found"));
                return;
            }
            
            try {
                Message message = queue.poll(timeoutMs, TimeUnit.MILLISECONDS);
                future.complete(message);
            } catch (InterruptedException e) {
                future.completeExceptionally(e);
            }
        });
        
        return future;
    }
    
    public void subscribe(String topic, MessageHandler handler) {
        BlockingQueue<Message> queue = topics.computeIfAbsent(
            topic,
            k -> new LinkedBlockingQueue<>()
        );
        
        consumerExecutor.execute(() -> {
            while (!Thread.currentThread().isInterrupted()) {
                try {
                    Message message = queue.take();
                    handler.handle(message);
                } catch (InterruptedException e) {
                    Thread.currentThread().interrupt();
                    break;
                }
            }
        });
    }
    
    public long getQueueSize(String topic) {
        BlockingQueue<Message> queue = topics.get(topic);
        return queue != null ? queue.size() : 0;
    }
    
    public void shutdown() {
        consumerExecutor.shutdown();
    }
    
    @FunctionalInterface
    public interface MessageHandler {
        void handle(Message message);
    }
}



