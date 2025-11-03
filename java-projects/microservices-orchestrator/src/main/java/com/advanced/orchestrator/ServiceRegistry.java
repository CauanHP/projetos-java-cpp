package com.advanced.orchestrator;

import java.net.InetSocketAddress;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.CopyOnWriteArrayList;
import java.util.List;

/**
 * Service registry for microservices discovery
 */
public class ServiceRegistry {
    private final Map<String, List<ServiceInstance>> services;
    
    public ServiceRegistry() {
        this.services = new ConcurrentHashMap<>();
    }
    
    public synchronized void register(String serviceName, ServiceInstance instance) {
        services.computeIfAbsent(serviceName, k -> new CopyOnWriteArrayList<>()).add(instance);
        System.out.println("Registered: " + serviceName + " at " + instance.getAddress());
    }
    
    public synchronized void unregister(String serviceName, ServiceInstance instance) {
        List<ServiceInstance> instances = services.get(serviceName);
        if (instances != null) {
            instances.remove(instance);
        }
    }
    
    public ServiceInstance discover(String serviceName) {
        List<ServiceInstance> instances = services.get(serviceName);
        if (instances == null || instances.isEmpty()) {
            return null;
        }
        // Simple round-robin load balancing
        return instances.get((int) (System.currentTimeMillis() % instances.size()));
    }
    
    public List<ServiceInstance> getAllInstances(String serviceName) {
        return services.get(serviceName);
    }
    
    public static class ServiceInstance {
        private final String id;
        private final InetSocketAddress address;
        private final long heartbeatTime;
        
        public ServiceInstance(String id, InetSocketAddress address) {
            this.id = id;
            this.address = address;
            this.heartbeatTime = System.currentTimeMillis();
        }
        
        public String getId() {
            return id;
        }
        
        public InetSocketAddress getAddress() {
            return address;
        }
        
        public long getHeartbeatTime() {
            return heartbeatTime;
        }
    }
}



